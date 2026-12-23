/* TL-73 coil driver PCB V2.0 test application.
 *
 * app_tick_1ms() runs from a timer interrupt and owns everything that protects the hardware.
 * app_poll() runs from the main loop and handles the serial link, temperatures and magnetometer.
 * The text protocol is described in Test_Firmware/README.md. */
#include "app.h"

#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "board.h"
#include "config.h"
#include "rm3100.h"

typedef enum { ST_OFF, ST_PINS, ST_WAKE, ST_ON, ST_RAMPDOWN, ST_TRIP, ST_CLEARING } state_t;
static const char *const STATE_NAME[] = { "OFF", "PINS", "WAKE", "ON", "RAMPDOWN", "TRIP", "CLEARING" };

typedef enum { TRIP_NONE, TRIP_STOP, TRIP_NFAULT, TRIP_OVERCURRENT, TRIP_SENSOR,
               TRIP_DRIVER_TEMP, TRIP_COIL_TEMP, TRIP_COMMS } trip_t;
static const char *const TRIP_NAME[] = { "NONE", "STOP", "NFAULT", "OVERCURRENT", "SENSOR",
                                         "DRIVER_TEMP", "COIL_TEMP", "COMMS" };
static const char AXIS_NAME[] = "XYZ";

typedef struct {
    volatile state_t state;
    volatile trip_t  trip;
    volatile bool    trip_event;    /* trip not yet reported on the serial link */
    volatile bool    clear_event;
    int      timer_ms;
    int      duty_set, duty_now;    /* signed, unit 0.01 % */
    int      limit_ma;
    int      over_ms, nfault_ms, sensor_ms;
    float    current_ma, peak_ma, ipropi_ma;
    int      trip_ma;               /* coil current at the moment of the trip */
    float    zero_code, zero_sum;
    bool     zero_ok;
    int      driver_dc, coil_dc;    /* 0.1 C, or TEMP_OPEN / TEMP_SHORT */
    int      hot_driver, hot_coil;
} axis_t;

static axis_t      axis[AXIS_COUNT];
static board_adc_t adc;
static rm3100_t    mag;

static volatile bool stop_closed;
static int           stop_open_ms;
static volatile int  zero_left;       /* samples still to take, 0 = idle */
static volatile bool zero_event;
static volatile uint32_t last_command_ms;

static uint32_t pwm_hz = PWM_FREQ_DEFAULT_HZ;
static bool     led_auto = true, led_state[LED_COUNT];
static bool     fan_on, buzzer_on;
static uint32_t beep_end_ms;
static bool     beeping;
static int      spare_mode = SPARE_INPUT;
static uint32_t next_telemetry_ms, next_temp_ms;

/* ---------------------------------------------------------------- serial output */

static void send(const char *fmt, ...)
{
    static char buf[768];
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(buf, sizeof buf - 2, fmt, ap);
    va_end(ap);
    if (n < 0)
        return;
    if (n > (int)sizeof buf - 3)
        n = sizeof buf - 3;
    buf[n++] = '\r';
    buf[n++] = '\n';
    board_write(buf, (size_t)n);
}

/* ---------------------------------------------------------------- outputs */

/* One side held high, the other pulsed low (high-side slow decay).
 * Positive duty drives current from coil + to coil -. Zero duty is a brake (both inputs high). */
static void apply_duty(int ax)
{
    int d = axis[ax].duty_now;
    if (d >= 0)
        board_pwm_set(ax, DUTY_FULL, DUTY_FULL - d);
    else
        board_pwm_set(ax, DUTY_FULL + d, DUTY_FULL);
}

static void coast(int ax)
{
    axis[ax].duty_set = axis[ax].duty_now = 0;
    board_pwm_set(ax, 0, 0);
}

static void go_off(int ax)
{
    board_driver_enable(ax, false);
    coast(ax);
    axis[ax].state = ST_OFF;
}

static void trip(int ax, trip_t reason)
{
    /* After nFAULT the driver has already latched itself off. Keeping it awake preserves that
     * latch, so CLR can prove that the 30 us reset pulse works. Every other trip puts it to sleep. */
    if (reason != TRIP_NFAULT)
        board_driver_enable(ax, false);
    coast(ax);
    axis[ax].trip = reason;
    axis[ax].trip_ma = (int)lroundf(axis[ax].current_ma);
    axis[ax].state = ST_TRIP;
    axis[ax].trip_event = true;
}

static bool bridge_live(int ax)
{
    state_t s = axis[ax].state;
    return s == ST_WAKE || s == ST_ON || s == ST_RAMPDOWN;
}

static bool any_in_state(state_t s)
{
    for (int i = 0; i < AXIS_COUNT; i++)
        if (axis[i].state == s)
            return true;
    return false;
}

/* ---------------------------------------------------------------- 1 ms tick */

static int step_towards(int now, int target, int step)
{
    if (now < target)
        return now + step < target ? now + step : target;
    return now - step > target ? now - step : target;
}

static void measure(int ax)
{
    axis_t *a = &axis[ax];
    float mv_per_code = adc.vdda_mv / ADC_FULL_SCALE;
    a->current_ma = (adc.isense[ax] - a->zero_code) * mv_per_code / ISENSE_V_PER_A;
    a->ipropi_ma = adc.ipropi[ax] * mv_per_code / IPROPI_V_PER_A;
    if (fabsf(a->current_ma) > fabsf(a->peak_ma))
        a->peak_ma = a->current_ma;
}

static void protect(int ax)
{
    axis_t *a = &axis[ax];
    if (!stop_closed) {
        trip(ax, TRIP_STOP);
        return;
    }
    if (a->state == ST_WAKE)
        return;

    a->nfault_ms = board_nfault_high(ax) ? 0 : a->nfault_ms + 1;
    if (a->nfault_ms >= 2) {
        trip(ax, TRIP_NFAULT);
        return;
    }

    /* A saturated amplifier output means the current is unknown. */
    bool railed = adc.isense[ax] < 15.0f || adc.isense[ax] > 4080.0f;
    a->sensor_ms = railed ? a->sensor_ms + 1 : 0;
    if (a->sensor_ms >= OC_TRIP_MS) {
        trip(ax, TRIP_SENSOR);
        return;
    }

    /* The INA240 is the main measurement. IPROPI covers it if the INA240 reads low. */
    float i = fabsf(a->current_ma);
    bool over = i > a->limit_ma || a->ipropi_ma > a->limit_ma * 1.25f + 300.0f;
    bool far_over = i > a->limit_ma * (OC_FAST_PERCENT / 100.0f);
    a->over_ms = over ? a->over_ms + 1 : 0;
    if (far_over || a->over_ms >= OC_TRIP_MS) {
        trip(ax, TRIP_OVERCURRENT);
        return;
    }

    if (board_millis() - last_command_ms > COMMS_TIMEOUT_MS)
        trip(ax, TRIP_COMMS);
}

static void run_axis(int ax)
{
    axis_t *a = &axis[ax];
    switch (a->state) {
    case ST_PINS:
        if (board_millis() - last_command_ms > COMMS_TIMEOUT_MS) {
            go_off(ax);
            break;
        }
        /* fall through */
    case ST_ON:
        a->duty_now = step_towards(a->duty_now, a->duty_set, RAMP_STEP);
        apply_duty(ax);
        break;
    case ST_WAKE:
        if (--a->timer_ms <= 0) {
            a->over_ms = a->nfault_ms = a->sensor_ms = 0;
            a->state = ST_ON;
            apply_duty(ax);
        }
        break;
    case ST_RAMPDOWN:
        a->duty_now = step_towards(a->duty_now, 0, RAMP_DOWN_STEP);
        apply_duty(ax);
        if (a->duty_now == 0 && --a->timer_ms <= 0)
            go_off(ax);
        break;
    case ST_CLEARING:
        if (--a->timer_ms <= 0) {
            if (board_nfault_high(ax)) {
                go_off(ax);
                a->trip = TRIP_NONE;
                a->clear_event = true;
            } else {
                trip(ax, TRIP_NFAULT);
            }
        }
        break;
    case ST_OFF:
    case ST_TRIP:
        break;
    }
}

static void run_zero(void)
{
    if (zero_left == 0)
        return;
    for (int i = 0; i < AXIS_COUNT; i++)
        axis[i].zero_sum += adc.isense[i];
    if (--zero_left > 0)
        return;
    float limit_codes = ZERO_MAX_MA * ISENSE_V_PER_A * ADC_FULL_SCALE / adc.vdda_mv;
    for (int i = 0; i < AXIS_COUNT; i++) {
        float mean = axis[i].zero_sum / ZERO_SAMPLES;
        axis[i].zero_ok = fabsf(mean - ISENSE_ZERO_CODE) <= limit_codes;
        axis[i].zero_code = axis[i].zero_ok ? mean : ISENSE_ZERO_CODE;
    }
    zero_event = true;
}

void app_tick_1ms(void)
{
    board_read_adc(&adc);

    stop_open_ms = board_stop_switch_closed() ? 0 : stop_open_ms + 1;
    if (stop_open_ms == 0)
        stop_closed = true;
    else if (stop_open_ms >= STOP_DEBOUNCE_MS)
        stop_closed = false;

    run_zero();
    for (int i = 0; i < AXIS_COUNT; i++) {
        measure(i);
        if (bridge_live(i))
            protect(i);
        run_axis(i);
    }
}

/* ---------------------------------------------------------------- temperatures */

static int ntc_decidegrees(float code, float beta)
{
    if (code > NTC_OPEN_CODE)
        return TEMP_OPEN;
    if (code < NTC_SHORT_CODE)
        return TEMP_SHORT;
    float r = NTC_PULLUP_OHM * code / (ADC_FULL_SCALE - code);
    float kelvin = 1.0f / (1.0f / 298.15f + logf(r / NTC_R25_OHM) / beta);
    return (int)lroundf((kelvin - 273.15f) * 10.0f);
}

/* Driver NTCs are soldered, so open or short is a fault. A coil NTC may be unplugged on the bench,
 * but a shorted one could be hiding a hot coil. */
static bool driver_temp_bad(const axis_t *a)
{
    return a->driver_dc == TEMP_OPEN || a->driver_dc == TEMP_SHORT || a->driver_dc >= TDRV_TRIP_DC;
}

static bool coil_temp_bad(const axis_t *a)
{
    return a->coil_dc == TEMP_SHORT || (a->coil_dc != TEMP_OPEN && a->coil_dc >= TCOIL_TRIP_DC);
}

static void check_temperatures(void)
{
    board_adc_t now;
    board_lock();
    now = adc;
    board_unlock();
    for (int i = 0; i < AXIS_COUNT; i++) {
        axis_t *a = &axis[i];
        a->driver_dc = ntc_decidegrees(now.ntc_driver[i], NTC_BETA_DRIVER);
        a->coil_dc = ntc_decidegrees(now.ntc_coil[i], NTC_BETA_COIL);
        a->hot_driver = driver_temp_bad(a) ? a->hot_driver + 1 : 0;
        a->hot_coil = coil_temp_bad(a) ? a->hot_coil + 1 : 0;
        board_lock();
        if (bridge_live(i)) {
            if (a->hot_driver >= TEMP_TRIP_COUNT)
                trip(i, TRIP_DRIVER_TEMP);
            else if (a->hot_coil >= TEMP_TRIP_COUNT)
                trip(i, TRIP_COIL_TEMP);
        }
        board_unlock();
    }
}

/* ---------------------------------------------------------------- commands */

/* Reads a decimal number such as -12.5 as thousandths. */
static bool parse_milli(const char *s, int32_t *out)
{
    bool negative = false, digits = false;
    int64_t v = 0;
    int decimals = -1;
    if (!s)
        return false;
    if (*s == '-' || *s == '+')
        negative = *s++ == '-';
    for (; *s; s++) {
        if (*s == '.' && decimals < 0) {
            decimals = 0;
        } else if (*s >= '0' && *s <= '9') {
            digits = true;
            if (decimals < 3) {
                v = v * 10 + (*s - '0');
                if (decimals >= 0)
                    decimals++;
            }
            if (v > 2000000000)
                return false;
        } else {
            return false;
        }
    }
    for (int i = decimals < 0 ? 0 : decimals; i < 3; i++)
        v *= 10;
    if (!digits || v > 2000000000)
        return false;
    *out = (int32_t)(negative ? -v : v);
    return true;
}

static bool parse_flag(const char *s, bool *out)
{
    if (!s || (strcmp(s, "0") && strcmp(s, "1")))
        return false;
    *out = *s == '1';
    return true;
}

static int parse_axis(const char *s)
{
    const char *p = s && s[0] && !s[1] ? strchr(AXIS_NAME, s[0]) : NULL;
    return p ? (int)(p - AXIS_NAME) : -1;
}

static const char *cmd_enable(int ax, bool on)
{
    axis_t *a = &axis[ax];
    if (!on) {
        if (a->state == ST_ON || a->state == ST_WAKE) {
            a->duty_set = 0;
            a->timer_ms = BRAKE_HOLD_MS;
            a->state = ST_RAMPDOWN;
        } else if (a->state == ST_PINS) {
            go_off(ax);
        }
        return NULL;
    }
    if (a->state == ST_ON || a->state == ST_WAKE)
        return NULL;
    if (a->state == ST_TRIP || a->state == ST_CLEARING)
        return "axis is tripped, send CLR first";
    if (a->state != ST_OFF)
        return "axis is not off yet";
    if (!stop_closed)
        return "stop switch is open";
    if (zero_left)
        return "current zero is running";
    if (!a->zero_ok)
        return "current sense offset is out of range";
    if (driver_temp_bad(a))
        return "driver temperature sensor is open, shorted or too hot";
    if (coil_temp_bad(a))
        return "coil temperature sensor is shorted or too hot";
    coast(ax);
    a->timer_ms = WAKE_MS;
    a->state = ST_WAKE;
    board_driver_enable(ax, true);
    return NULL;
}

static const char *cmd_pins(int ax, bool on)
{
    axis_t *a = &axis[ax];
    if (!on) {
        if (a->state == ST_PINS)
            go_off(ax);
        return NULL;
    }
    if (a->state == ST_PINS)
        return NULL;
    if (a->state != ST_OFF)
        return "axis must be off";
    coast(ax);
    a->state = ST_PINS;
    return NULL;
}

static const char *cmd_duty(int ax, const char *arg)
{
    axis_t *a = &axis[ax];
    int32_t milli;
    if (!parse_milli(arg, &milli) || milli < -100000 || milli > 100000)
        return "duty must be -100 to 100 percent";
    if (a->state != ST_ON && a->state != ST_WAKE && a->state != ST_PINS)
        return "axis is off";
    a->duty_set = milli / 10;
    return NULL;
}

static const char *cmd_limit(int ax, const char *arg)
{
    int32_t ma;
    if (!parse_milli(arg, &ma) || ma < ILIM_MIN_MA || ma > ILIM_MAX_MA)
        return "limit must be 0.1 to 4.4 A";
    axis[ax].limit_ma = ma;
    return NULL;
}

static void cmd_clear(int ax)
{
    axis_t *a = &axis[ax];
    if (a->state != ST_TRIP)
        return;
    if (a->trip == TRIP_NFAULT) {
        board_driver_clear_pulse(ax);
        a->timer_ms = CLEAR_WAIT_MS;
        a->state = ST_CLEARING;
    } else {
        go_off(ax);
        a->trip = TRIP_NONE;
        a->clear_event = true;
    }
}

static const char *cmd_frequency(const char *arg)
{
    int32_t milli;
    if (!parse_milli(arg, &milli) || milli < PWM_FREQ_MIN_HZ * 1000 || milli > PWM_FREQ_MAX_HZ * 1000)
        return "frequency must be 5000 to 50000 Hz";
    for (int i = 0; i < AXIS_COUNT; i++)
        if (bridge_live(i))
            return "turn every axis off first";
    pwm_hz = (uint32_t)(milli / 1000);
    board_pwm_frequency(pwm_hz);
    return NULL;
}

static const char *cmd_zero(void)
{
    if (zero_left)
        return NULL;
    for (int i = 0; i < AXIS_COUNT; i++) {
        if (bridge_live(i))
            return "turn every axis off first";
        axis[i].zero_sum = 0.0f;
    }
    zero_left = ZERO_SAMPLES;
    return NULL;
}

static const char *cmd_led(const char *which, const char *arg)
{
    static const char *const NAME[LED_COUNT] = { "IDLE", "RUN", "FAULT" };
    bool on;
    if (which && !strcmp(which, "AUTO")) {
        led_auto = true;
        return NULL;
    }
    for (int i = 0; i < LED_COUNT; i++) {
        if (which && !strcmp(which, NAME[i]) && parse_flag(arg, &on)) {
            led_auto = false;
            led_state[i] = on;
            return NULL;
        }
    }
    return "use LED AUTO or LED <IDLE|RUN|FAULT> <0|1>";
}

static const char *cmd_spare(const char *arg)
{
    if (arg && !strcmp(arg, "IN"))
        spare_mode = SPARE_INPUT;
    else if (arg && !strcmp(arg, "0"))
        spare_mode = SPARE_LOW;
    else if (arg && !strcmp(arg, "1"))
        spare_mode = SPARE_HIGH;
    else
        return "use SPARE <IN|0|1>";
    board_spare(spare_mode);
    return NULL;
}

static const char *cmd_beep(const char *arg)
{
    int32_t milli;
    if (!parse_milli(arg, &milli) || milli < 10000 || milli > 5000000)
        return "beep must be 10 to 5000 ms";
    beep_end_ms = board_millis() + (uint32_t)(milli / 1000);
    beeping = true;
    return NULL;
}

static void send_help(void)
{
    send("# ID | PING | STOP | ZERO | FREQ <Hz> | MAG");
    send("# EN <X|Y|Z> <0|1> | PINS <axis> <0|1> | DUTY <axis> <-100..100> | ILIM <axis> <A> | CLR <axis>");
    send("# FAN <0|1> | BUZ <0|1> | BEEP <ms> | LED AUTO | LED <IDLE|RUN|FAULT> <0|1> | SPARE <IN|0|1>");
}

static const char *run_command(char *argv[], int argc)
{
    const char *cmd = argv[0], *a1 = argc > 1 ? argv[1] : NULL, *a2 = argc > 2 ? argv[2] : NULL;
    const char *err = NULL;
    bool on;

    if (!strcmp(cmd, "PING"))
        return NULL;
    if (!strcmp(cmd, "ID")) {
        send("ID name=%s version=%s reset=%s", FW_NAME, FW_VERSION, board_reset_cause());
        return NULL;
    }
    if (!strcmp(cmd, "HELP")) {
        send_help();
        return NULL;
    }
    if (!strcmp(cmd, "STOP")) {
        board_lock();
        for (int i = 0; i < AXIS_COUNT; i++)
            if (axis[i].state != ST_TRIP && axis[i].state != ST_CLEARING)
                go_off(i);
        board_unlock();
        return NULL;
    }
    if (!strcmp(cmd, "FAN")) {
        if (!parse_flag(a1, &on))
            return "use FAN <0|1>";
        board_fan(fan_on = on);
        return NULL;
    }
    if (!strcmp(cmd, "BUZ")) {
        if (!parse_flag(a1, &on))
            return "use BUZ <0|1>";
        beeping = false;
        buzzer_on = on;
        return NULL;
    }
    if (!strcmp(cmd, "BEEP"))
        return cmd_beep(a1);
    if (!strcmp(cmd, "LED"))
        return cmd_led(a1, a2);
    if (!strcmp(cmd, "SPARE"))
        return cmd_spare(a1);
    if (!strcmp(cmd, "MAG")) {
        rm3100_restart(&mag);
        return NULL;
    }

    if (!strcmp(cmd, "ZERO") || !strcmp(cmd, "FREQ")) {
        board_lock();
        err = cmd[0] == 'Z' ? cmd_zero() : cmd_frequency(a1);
        board_unlock();
        return err;
    }

    bool is_en = !strcmp(cmd, "EN"), is_pins = !strcmp(cmd, "PINS"), is_duty = !strcmp(cmd, "DUTY");
    bool is_limit = !strcmp(cmd, "ILIM"), is_clear = !strcmp(cmd, "CLR");
    if (!is_en && !is_pins && !is_duty && !is_limit && !is_clear)
        return "unknown command";
    int ax = parse_axis(a1);
    if (ax < 0)
        return "axis must be X, Y or Z";
    if ((is_en || is_pins) && !parse_flag(a2, &on))
        return "value must be 0 or 1";
    board_lock();
    if (is_en)
        err = cmd_enable(ax, on);
    else if (is_pins)
        err = cmd_pins(ax, on);
    else if (is_duty)
        err = cmd_duty(ax, a2);
    else if (is_limit)
        err = cmd_limit(ax, a2);
    else
        cmd_clear(ax);
    board_unlock();
    return err;
}

static void handle_line(char *line)
{
    char echo[64], *argv[4];
    int argc = 0;
    for (char *p = line; *p; p++)
        if (*p >= 'a' && *p <= 'z')
            *p = (char)(*p - 'a' + 'A');
    snprintf(echo, sizeof echo, "%s", line);
    for (char *t = strtok(line, " \t"); t && argc < 4; t = strtok(NULL, " \t"))
        argv[argc++] = t;
    if (argc == 0)
        return;
    uint32_t previous_ms = last_command_ms;
    last_command_ms = board_millis();
    const char *err = run_command(argv, argc);
    if (err) {
        last_command_ms = previous_ms;   /* noise on the line must not keep the outputs alive */
        send("ERR %s: %s", echo, err);
    } else {
        send("OK %s", echo);
    }
}

static void read_commands(void)
{
    static char line[64];
    static size_t len;
    static bool too_long;
    int c;
    while ((c = board_getc()) >= 0) {
        if (c == '\r' || c == '\n') {
            line[len] = '\0';
            if (too_long)
                send("ERR line too long");
            else if (len)
                handle_line(line);
            len = 0;
            too_long = false;
        } else if (len < sizeof line - 1) {
            line[len++] = (char)c;
        } else {
            too_long = true;
        }
    }
}

/* ---------------------------------------------------------------- telemetry */

static int code_to_mv(float code, float vdda_mv)
{
    return (int)lroundf(code * vdda_mv / ADC_FULL_SCALE);
}

static int axis_text(char *out, size_t size, int ax)
{
    axis_t a;
    board_adc_t v;
    board_lock();
    a = axis[ax];
    axis[ax].peak_ma = 0.0f;
    v = adc;
    board_unlock();
    int zero_ma = (int)lroundf((a.zero_code - ISENSE_ZERO_CODE) * v.vdda_mv / ADC_FULL_SCALE / ISENSE_V_PER_A);
    return snprintf(out, size, " %c=%s,%s,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d",
                    AXIS_NAME[ax], STATE_NAME[a.state], TRIP_NAME[a.trip], a.duty_set, a.duty_now,
                    (int)lroundf(a.current_ma), (int)lroundf(a.peak_ma), (int)lroundf(a.ipropi_ma),
                    board_nfault_high(ax), a.limit_ma, a.driver_dc, a.coil_dc,
                    code_to_mv(v.isense[ax], v.vdda_mv), code_to_mv(v.ipropi[ax], v.vdda_mv),
                    code_to_mv(v.ntc_driver[ax], v.vdda_mv), code_to_mv(v.ntc_coil[ax], v.vdda_mv),
                    zero_ma, a.zero_ok);
}

static void send_telemetry(uint32_t now)
{
    static const char *const BUS[] = { "NONE", "I2C", "SPI" };
    static const char *const SPARE[] = { "IN", "0", "1" };
    char axes[420];
    int n = 0;
    for (int i = 0; i < AXIS_COUNT; i++)
        n += axis_text(axes + n, sizeof axes - (size_t)n, i);
    send("TLM ms=%lu vdda=%d mcu=%d run=%d freq=%lu%s mag=%s,%u,%d,%ld,%ld,%ld,%lu io=%d,%d,%d,%d,%d,%d,%s,%d",
         (unsigned long)now, (int)lroundf(adc.vdda_mv), (int)lroundf(adc.mcu_temp_c * 10.0f),
         stop_closed, (unsigned long)pwm_hz, axes,
         BUS[mag.bus], mag.addr, mag.drdy_ok, (long)mag.field_nt[0], (long)mag.field_nt[1],
         (long)mag.field_nt[2], (unsigned long)mag.samples,
         fan_on, buzzer_on || beeping, led_auto, led_state[LED_IDLE], led_state[LED_RUN],
         led_state[LED_FAULT], SPARE[spare_mode], board_spare_level());
}

static void send_events(void)
{
    for (int i = 0; i < AXIS_COUNT; i++) {
        if (axis[i].trip_event) {
            axis[i].trip_event = false;
            send("EVT TRIP %c %s %d", AXIS_NAME[i], TRIP_NAME[axis[i].trip], axis[i].trip_ma);
        }
        if (axis[i].clear_event) {
            axis[i].clear_event = false;
            send("EVT CLEARED %c", AXIS_NAME[i]);
        }
    }
    if (zero_event) {
        zero_event = false;
        send("EVT ZERO %s %s %s", axis[0].zero_ok ? "OK" : "FAIL", axis[1].zero_ok ? "OK" : "FAIL",
             axis[2].zero_ok ? "OK" : "FAIL");
    }
}

static void update_panel(uint32_t now)
{
    if (led_auto) {
        bool fault = any_in_state(ST_TRIP) || any_in_state(ST_CLEARING) || !stop_closed;
        bool run = any_in_state(ST_ON) || any_in_state(ST_WAKE) || any_in_state(ST_RAMPDOWN);
        led_state[LED_FAULT] = fault;
        led_state[LED_RUN] = run;
        led_state[LED_IDLE] = !fault && !run;
    }
    for (int i = 0; i < LED_COUNT; i++)
        board_led(i, led_state[i]);
    if (beeping && (int32_t)(now - beep_end_ms) >= 0)
        beeping = false;
    if (now - last_command_ms > COMMS_TIMEOUT_MS)
        buzzer_on = false;
    board_buzzer(buzzer_on || beeping);
}

/* ---------------------------------------------------------------- entry points */

void app_init(void)
{
    board_lock();
    board_read_adc(&adc);
    for (int i = 0; i < AXIS_COUNT; i++) {
        axis[i].zero_code = ISENSE_ZERO_CODE;
        axis[i].limit_ma = ILIM_DEFAULT_MA;
        go_off(i);
    }
    zero_left = ZERO_SAMPLES;   /* the drivers are asleep, so take the current zero now */
    board_pwm_frequency(pwm_hz);
    board_spare(spare_mode);
    rm3100_restart(&mag);
    board_unlock();
    check_temperatures();
    send("ID name=%s version=%s reset=%s", FW_NAME, FW_VERSION, board_reset_cause());
}

void app_poll(void)
{
    uint32_t now = board_millis();
    read_commands();
    if ((int32_t)(now - next_temp_ms) >= 0) {
        next_temp_ms = now + TEMP_CHECK_MS;
        check_temperatures();
    }
    rm3100_poll(&mag, now);
    update_panel(now);
    send_events();
    if ((int32_t)(now - next_telemetry_ms) >= 0) {
        next_telemetry_ms = now + TELEMETRY_MS;
        send_telemetry(now);
    }
}
