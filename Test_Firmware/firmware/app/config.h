/* TL-73 coil driver PCB V2.0: scaling, limits and timing used by the test firmware.
 * Every number that depends on the board or on a safety choice is in this file. */
#ifndef CONFIG_H
#define CONFIG_H

#define FW_NAME              "TL73-V2-TEST"
#define FW_VERSION           "1.0"

/* ---- analog scaling (schematic V2.0) ---- */
#define ADC_FULL_SCALE       4095.0f
#define ISENSE_V_PER_A       0.2f      /* 10 mOhm shunt x INA240A1 gain 20 */
#define ISENSE_ZERO_CODE     2047.5f   /* INA240 reference is half of the 3.3 V rail */
#define IPROPI_V_PER_A       0.509f    /* DRV8262: 212 uA/A into 2.4 kOhm */
#define NTC_PULLUP_OHM       10000.0f
#define NTC_R25_OHM          10000.0f
#define NTC_BETA_COIL        3988.0f   /* B57861S0103 on the coil */
#define NTC_BETA_DRIVER      3940.0f   /* 0805 NTC beside each DRV8262 */

/* ---- current limits (mA) ---- */
#define ILIM_DEFAULT_MA      1000      /* low on purpose for first power-up; raise it in the GUI */
#define ILIM_MIN_MA          100
#define ILIM_MAX_MA          4400      /* DRV8262 DC capability at 85 C ambient, single-bridge mode */
#define OC_TRIP_MS           5         /* time above the limit before the axis trips */
#define OC_FAST_PERCENT      150       /* above this percentage of the limit: trip at once */
#define ZERO_MAX_MA          500       /* larger current-sense offsets are treated as a board fault */

/* ---- temperature limits (0.1 C) ---- */
#define TDRV_TRIP_DC         1200      /* driver NTC shutdown, from the schematic (warning is 850) */
#define TCOIL_TRIP_DC        800       /* coil NTC shutdown: not in the design files, chosen here */
#define TEMP_OPEN            9999      /* sentinel: NTC unplugged */
#define TEMP_SHORT           (-9999)   /* sentinel: NTC input shorted to ground */
#define NTC_OPEN_CODE        4000.0f
#define NTC_SHORT_CODE       40.0f

/* ---- PWM ---- */
#define PWM_FREQ_DEFAULT_HZ  20000
#define PWM_FREQ_MIN_HZ      5000
#define PWM_FREQ_MAX_HZ      50000
#define DUTY_FULL            10000     /* duty unit: 0.01 % */
#define RAMP_STEP            5         /* duty units per ms: 50 % per second */
#define RAMP_DOWN_STEP       50        /* used when an axis is switched off: 0.2 s from full */
#define BRAKE_HOLD_MS        50        /* coil current decays here before the driver sleeps */

/* ---- timing (ms) ---- */
#define WAKE_MS              3         /* DRV8262 wake-up is 1 ms maximum */
#define CLEAR_WAIT_MS        3
#define STOP_DEBOUNCE_MS     2
#define COMMS_TIMEOUT_MS     1500      /* no command for this long: every axis goes off */
#define TELEMETRY_MS         100
#define TEMP_CHECK_MS        20
#define TEMP_TRIP_COUNT      3
#define ZERO_SAMPLES         200

#endif
