#ifndef APP_H
#define APP_H
void app_init(void);
void app_tick_1ms(void);   /* called every 1 ms from a timer interrupt: protection, ramps, PWM */
void app_poll(void);       /* called from the main loop: commands, temperatures, magnetometer, telemetry */
#endif
