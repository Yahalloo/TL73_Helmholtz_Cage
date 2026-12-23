/* A simulated V2.0 board for testing on a PC (Linux or macOS). It runs the real firmware/app code.
 *
 * It opens a pseudo serial port and prints its name. Test conditions are set on standard input:
 *   stop 0|1        stop switch open or closed        vm <V>            coil supply
 *   fault <axis>    latch an nFAULT (0=X 1=Y 2=Z)     load <axis> <ohm> coil resistance
 *   tdrv <axis> <C> driver NTC (999 = open)           tcoil <axis> <C>  coil NTC (999 = unplugged)
 *   offset <axis> <A> INA240 offset                   mag none|i2c|spi  magnetometer connection
 */
#define _GNU_SOURCE
#include <fcntl.h>
#include <math.h>
#include <poll.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>
#include <time.h>
#include <unistd.h>

#include "app.h"
#include "board.h"
#include "config.h"

#define COIL_H 0.021
#define DT     0.001
#define VDDA   3300.0f

typedef struct {
    double i, load, t_driver, t_coil, fixed_driver, fixed_coil, offset;
    int    duty_a, duty_b, awake_ms;
    bool   enable, latched;
} sim_axis_t;

static sim_axis_t sim[AXIS_COUNT];
static double     vm = 48.0;
static bool       stop_closed = true, spare_out;
static int        spare_mode, serial_fd, mag_bus = MAG_BUS_I2C;
static uint32_t   now_ms, mag_ready_ms;

static bool bridge_awake(const sim_axis_t *a)
{
    return a->enable && stop_closed && a->awake_ms >= 1 && vm > 4.5 && !a->latched;
}

static void step_physics(void)
{
    for (int k = 0; k < AXIS_COUNT; k++) {
        sim_axis_t *a = &sim[k];
        bool awake_pin = a->enable && stop_closed;
        a->awake_ms = awake_pin ? a->awake_ms + 1 : 0;
        if (!awake_pin)
            a->latched = false;
        if (bridge_awake(a) && (a->duty_a || a->duty_b)) {
            double target = vm * (a->duty_a - a->duty_b) / DUTY_FULL / a->load;
            a->i = target + (a->i - target) * exp(-DT * a->load / COIL_H);
        } else {
            double drop = vm / COIL_H * DT;
            a->i = fabs(a->i) < drop ? 0.0 : a->i - copysign(drop, a->i);
        }
        a->t_driver += (24.0 + 1.5 * a->i * a->i - a->t_driver) * DT / 5.0;
        a->t_coil += (23.0 + 2.5 * a->i * a->i - a->t_coil) * DT / 20.0;
    }
}

static float noise(void) { return (float)(rand() % 100 - 50) / 100.0f; }

static float ntc_code(double celsius, double beta)
{
    if (celsius >= 999.0)
        return ADC_FULL_SCALE;
    double r = NTC_R25_OHM * exp(beta * (1.0 / (celsius + 273.15) - 1.0 / 298.15));
    return (float)(ADC_FULL_SCALE * r / (r + NTC_PULLUP_OHM)) + noise();
}

static float clamp(float code) { return code < 0 ? 0 : code > ADC_FULL_SCALE ? ADC_FULL_SCALE : code; }

void board_read_adc(board_adc_t *out)
{
    for (int k = 0; k < AXIS_COUNT; k++) {
        const sim_axis_t *a = &sim[k];
        out->isense[k] = clamp((float)((1650.0 + 200.0 * (a->i + a->offset)) / VDDA * ADC_FULL_SCALE) + noise());
        bool on = bridge_awake(a) && (a->duty_a || a->duty_b);
        out->ipropi[k] = on ? clamp((float)(509.0 * fabs(a->i) / VDDA * ADC_FULL_SCALE)) : 0.0f;
        out->ntc_driver[k] = ntc_code(a->fixed_driver ? a->fixed_driver : a->t_driver, NTC_BETA_DRIVER);
        out->ntc_coil[k] = ntc_code(a->fixed_coil ? a->fixed_coil : a->t_coil, NTC_BETA_COIL);
    }
    out->vdda_mv = VDDA;
    out->mcu_temp_c = 31.5f;
}

uint32_t    board_millis(void) { return now_ms; }
const char *board_reset_cause(void) { return "SIMULATION"; }
void        board_lock(void) {}
void        board_unlock(void) {}
bool        board_stop_switch_closed(void) { return stop_closed; }
bool        board_nfault_high(int k) { return !sim[k].latched; }
void        board_driver_enable(int k, bool on) { sim[k].enable = on; }
void        board_driver_clear_pulse(int k) { sim[k].latched = false; }
void        board_pwm_set(int k, int a, int b) { sim[k].duty_a = a; sim[k].duty_b = b; }
void        board_pwm_frequency(uint32_t hz) { (void)hz; }
void        board_led(int led, bool on) { (void)led; (void)on; }
void        board_fan(bool on) { (void)on; }
void        board_buzzer(bool on) { (void)on; }
void        board_spare(int mode) { spare_mode = mode; spare_out = mode == SPARE_HIGH; }
bool        board_spare_level(void) { return spare_out; }
bool        board_mag_drdy(void) { return now_ms >= mag_ready_ms; }

bool board_mag_write(int bus, uint8_t addr, uint8_t reg, const uint8_t *data, size_t len)
{
    (void)reg; (void)data; (void)len;
    return bus == mag_bus && (bus == MAG_BUS_SPI || addr == 0x20);
}

bool board_mag_read(int bus, uint8_t addr, uint8_t reg, uint8_t *data, size_t len)
{
    memset(data, 0, len);
    if (bus != mag_bus || (bus == MAG_BUS_I2C && addr != 0x20))
        return bus == MAG_BUS_SPI;         /* SPI cannot tell that nobody answers */
    if (reg == 0x36)
        data[0] = 0x22;
    if (reg == 0x34)
        data[0] = board_mag_drdy() ? 0x80 : 0;
    if (reg == 0x24) {
        static const double earth[3] = { 17.2, -4.1, -49.6 };
        for (int k = 0; k < 3; k++) {
            int32_t raw = (int32_t)((earth[k] + 31.0 * sim[k].i + 0.05 * (double)noise()) * 75.0);
            data[3 * k] = (uint8_t)(raw >> 16);
            data[3 * k + 1] = (uint8_t)(raw >> 8);
            data[3 * k + 2] = (uint8_t)raw;
        }
        mag_ready_ms = now_ms + 27;
    }
    return true;
}

int board_getc(void)
{
    unsigned char c;
    return read(serial_fd, &c, 1) == 1 ? c : -1;
}

void board_write(const char *data, size_t len)
{
    ssize_t n = write(serial_fd, data, len);
    (void)n;
}

static void condition(char *line)
{
    char name[16] = "", word[16] = "";
    int k = 0;
    double v = 0;
    sscanf(line, "%15s %15s %lf", name, word, &v);
    k = atoi(word) % AXIS_COUNT;
    if (!strcmp(name, "stop")) stop_closed = atoi(word);
    else if (!strcmp(name, "vm")) vm = atof(word);
    else if (!strcmp(name, "fault")) sim[k].latched = true;
    else if (!strcmp(name, "load")) sim[k].load = v;
    else if (!strcmp(name, "tdrv")) sim[k].fixed_driver = v;
    else if (!strcmp(name, "tcoil")) sim[k].fixed_coil = v;
    else if (!strcmp(name, "offset")) sim[k].offset = v;
    else if (!strcmp(name, "mag")) mag_bus = !strcmp(word, "i2c") ? MAG_BUS_I2C : !strcmp(word, "spi") ? MAG_BUS_SPI : MAG_BUS_NONE;
}

int main(void)
{
    serial_fd = posix_openpt(O_RDWR | O_NOCTTY | O_NONBLOCK);
    if (serial_fd < 0 || grantpt(serial_fd) || unlockpt(serial_fd))
        return 1;
    int keep_open = open(ptsname(serial_fd), O_RDWR | O_NOCTTY);
    struct termios t;
    tcgetattr(keep_open, &t);
    cfmakeraw(&t);
    tcsetattr(keep_open, TCSANOW, &t);
    printf("%s\n", ptsname(serial_fd));
    fflush(stdout);

    for (int k = 0; k < AXIS_COUNT; k++)
        sim[k] = (sim_axis_t){ .load = 8.0, .t_driver = 24.0, .t_coil = 23.0 };
    app_init();

    struct timespec next;
    clock_gettime(CLOCK_MONOTONIC, &next);
    for (;;) {
        now_ms++;
        step_physics();
        app_tick_1ms();
        app_poll();
        struct pollfd p = { .fd = 0, .events = POLLIN };
        if (poll(&p, 1, 0) > 0) {
            char line[80];
            ssize_t n = read(0, line, sizeof line - 1);
            if (n <= 0)
                return 0;
            line[n] = '\0';
            for (char *s = strtok(line, "\n"); s; s = strtok(NULL, "\n"))
                condition(s);
        }
        next.tv_nsec += 1000000;
        if (next.tv_nsec >= 1000000000) {
            next.tv_nsec -= 1000000000;
            next.tv_sec++;
        }
        clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &next, NULL);
    }
}
