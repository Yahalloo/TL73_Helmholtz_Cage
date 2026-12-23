#ifndef RM3100_H
#define RM3100_H
#include <stdbool.h>
#include <stdint.h>

typedef struct {
    int      bus;          /* MAG_BUS_NONE when no sensor answers */
    uint8_t  addr;         /* I2C address, 0 on SPI */
    bool     drdy_ok;      /* the DRDY pin has been seen high with data ready */
    int32_t  field_nt[3];
    uint32_t samples;
} rm3100_t;

void rm3100_poll(rm3100_t *m, uint32_t now_ms);
void rm3100_restart(rm3100_t *m);   /* forget the sensor and search again on the next poll */
#endif
