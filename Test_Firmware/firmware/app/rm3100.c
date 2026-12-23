/* PNI RM3100 magnetometer on J1301 (I2C) or J1302 (SPI). The bus is found automatically. */
#include "rm3100.h"
#include "board.h"

#define REG_CMM      0x01
#define REG_CCX      0x04
#define REG_TMRC     0x0B
#define REG_MX       0x24
#define REG_STATUS   0x34
#define REG_REVID    0x36
#define REVID_VALUE  0x22
#define NT_PER_UT    1000
#define LSB_PER_UT   75            /* gain at a cycle count of 200 */
#define POLL_MS      10
#define SEARCH_MS    2000
#define LOST_MS      1000

static uint32_t next_ms, last_sample_ms;

static bool configure(int bus, uint8_t addr)
{
    static const uint8_t cycle_count[6] = { 0, 200, 0, 200, 0, 200 };
    static const uint8_t rate = 0x96;             /* about 37 Hz */
    static const uint8_t continuous_xyz = 0x71;   /* DRDY after all three axes are measured */
    return board_mag_write(bus, addr, REG_CCX, cycle_count, sizeof cycle_count)
        && board_mag_write(bus, addr, REG_TMRC, &rate, 1)
        && board_mag_write(bus, addr, REG_CMM, &continuous_xyz, 1);
}

static bool try_sensor(rm3100_t *m, int bus, uint8_t addr)
{
    uint8_t id = 0;
    if (!board_mag_read(bus, addr, REG_REVID, &id, 1) || id != REVID_VALUE || !configure(bus, addr))
        return false;
    m->bus = bus;
    m->addr = addr;
    return true;
}

static void search(rm3100_t *m, uint32_t now_ms)
{
    if (!try_sensor(m, MAG_BUS_SPI, 0))
        for (uint8_t addr = 0x20; addr <= 0x23; addr++)
            if (try_sensor(m, MAG_BUS_I2C, addr))
                break;
    last_sample_ms = now_ms;
}

static int32_t to_nt(const uint8_t *b)
{
    int32_t raw = (int32_t)(((uint32_t)b[0] << 24) | ((uint32_t)b[1] << 16) | ((uint32_t)b[2] << 8)) / 256;
    return (int32_t)((int64_t)raw * NT_PER_UT / LSB_PER_UT);
}

void rm3100_restart(rm3100_t *m)
{
    *m = (rm3100_t){ .bus = MAG_BUS_NONE };
    next_ms = board_millis();
}

void rm3100_poll(rm3100_t *m, uint32_t now_ms)
{
    if ((int32_t)(now_ms - next_ms) < 0)
        return;
    if (m->bus == MAG_BUS_NONE) {
        next_ms = now_ms + SEARCH_MS;
        search(m, now_ms);
        if (m->bus != MAG_BUS_NONE)
            next_ms = now_ms + POLL_MS;
        return;
    }
    next_ms = now_ms + POLL_MS;

    uint8_t status = 0, raw[9];
    bool ok = board_mag_read(m->bus, m->addr, REG_STATUS, &status, 1);
    if (ok && (status & 0x80)) {
        bool drdy = board_mag_drdy();
        ok = board_mag_read(m->bus, m->addr, REG_MX, raw, sizeof raw);
        if (ok) {
            m->drdy_ok = drdy;
            for (int i = 0; i < 3; i++)
                m->field_nt[i] = to_nt(&raw[3 * i]);
            m->samples++;
            last_sample_ms = now_ms;
        }
    }
    if (now_ms - last_sample_ms > LOST_MS)
        rm3100_restart(m);
}
