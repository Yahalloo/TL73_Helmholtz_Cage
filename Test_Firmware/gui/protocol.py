"""Telemetry format of the TL-73 PCB V2.0 test firmware (see ../README.md)."""

from dataclasses import dataclass, field

AXES = ("X", "Y", "Z")
TEMP_OPEN = 9999
TEMP_SHORT = -9999


@dataclass
class Axis:
    state: str
    trip: str
    duty_set: float        # %
    duty: float            # %
    current: float         # A, from the INA240
    peak: float            # A, largest since the previous telemetry line
    ipropi: float          # A, magnitude reported by the DRV8262
    nfault_ok: bool
    limit: float           # A
    driver_temp: float     # C, or None when the sensor is not valid
    coil_temp: float
    driver_temp_note: str  # "", "open" or "shorted"
    coil_temp_note: str
    v_isense: float        # pin voltages, V
    v_ipropi: float
    v_driver_ntc: float
    v_coil_ntc: float
    zero_offset: float     # A, current-sense offset that the firmware removes
    zero_ok: bool

    @property
    def live(self):
        return self.state in ("WAKE", "ON", "RAMPDOWN")


@dataclass
class Telemetry:
    ms: int = 0
    vdda: float = 0.0
    mcu_temp: float = 0.0
    stop_closed: bool = False
    pwm_hz: int = 0
    axes: dict = field(default_factory=dict)
    mag_bus: str = "NONE"
    mag_addr: int = 0
    mag_drdy: bool = False
    field_ut: tuple = (0.0, 0.0, 0.0)
    mag_samples: int = 0
    fan: bool = False
    buzzer: bool = False
    led_auto: bool = True
    leds: tuple = (False, False, False)   # IDLE, RUN, FAULT
    spare_mode: str = "IN"
    spare_high: bool = False


def _temperature(text):
    value = int(text)
    if value == TEMP_OPEN:
        return None, "open"
    if value == TEMP_SHORT:
        return None, "shorted"
    return value / 10, ""


def _axis(text):
    f = text.split(",")
    if len(f) != 17:
        raise ValueError("axis field count")
    n = [int(v) for v in f[2:]]
    driver, driver_note = _temperature(f[9])
    coil, coil_note = _temperature(f[10])
    return Axis(
        state=f[0], trip=f[1], duty_set=n[0] / 100, duty=n[1] / 100,
        current=n[2] / 1000, peak=n[3] / 1000, ipropi=n[4] / 1000,
        nfault_ok=bool(n[5]), limit=n[6] / 1000,
        driver_temp=driver, coil_temp=coil, driver_temp_note=driver_note, coil_temp_note=coil_note,
        v_isense=n[9] / 1000, v_ipropi=n[10] / 1000, v_driver_ntc=n[11] / 1000, v_coil_ntc=n[12] / 1000,
        zero_offset=n[13] / 1000, zero_ok=bool(n[14]),
    )


def parse_telemetry(line):
    """Return a Telemetry for a "TLM ..." line. Raises ValueError or KeyError if it is damaged."""
    if not line.startswith("TLM "):
        raise ValueError("not telemetry")
    f = dict(part.split("=", 1) for part in line[4:].split())
    mag = f["mag"].split(",")
    io = f["io"].split(",")
    if len(mag) != 7 or len(io) != 8:
        raise ValueError("field count")
    return Telemetry(
        ms=int(f["ms"]), vdda=int(f["vdda"]) / 1000, mcu_temp=int(f["mcu"]) / 10,
        stop_closed=f["run"] == "1", pwm_hz=int(f["freq"]),
        axes={a: _axis(f[a]) for a in AXES},
        mag_bus=mag[0], mag_addr=int(mag[1]), mag_drdy=mag[2] == "1",
        field_ut=tuple(int(v) / 1000 for v in mag[3:6]), mag_samples=int(mag[6]),
        fan=io[0] == "1", buzzer=io[1] == "1", led_auto=io[2] == "1",
        leds=tuple(v == "1" for v in io[3:6]), spare_mode=io[6], spare_high=io[7] == "1",
    )
