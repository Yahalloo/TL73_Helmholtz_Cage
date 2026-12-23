"""Automatic board checks worked out from the telemetry, plus the items a person has to look at."""

from protocol import AXES

PASS, FAIL, WAIT = "PASS", "FAIL", "WAIT"

MANUAL = (
    ("IDLE LED (yellow, J203)", "Lights with the IDLE button"),
    ("RUN LED (green, J207)", "Lights with the RUN button"),
    ("FAULT LED (red, J208)", "Lights with the FAULT button"),
    ("Fan (J206)", "Spins with the Fan button (needs the 5 V rail)"),
    ("Buzzer (BZ201)", "Sounds with the Beep button (needs the 5 V rail)"),
)


class BoardChecks:
    """Feed every Telemetry to update(), then read rows(): (item, expected, measured, result)."""

    def __init__(self):
        self.last = None
        self.stop_seen = set()
        self.drive = {a: {} for a in AXES}       # +1 / -1 -> (duty, current, ipropi) that passed or failed

    def update(self, t):
        self.last = t
        self.stop_seen.add(t.stop_closed)
        for name, a in t.axes.items():
            settled = a.state == "ON" and a.duty == a.duty_set
            if settled and abs(a.duty) >= 1 and abs(a.current) >= 0.3:
                self.drive[name][1 if a.duty > 0 else -1] = (a.duty, a.current, a.ipropi)

    def rows(self):
        t = self.last
        if t is None:
            return []
        rows = [("3.3 V analog supply", "3.20 to 3.40 V", f"{t.vdda:.3f} V",
                 PASS if 3.2 <= t.vdda <= 3.4 else FAIL)]
        both = len(self.stop_seen) == 2
        rows.append(("Stop switch (J204, PB5)", "Seen closed and open",
                     "both seen" if both else f"only {'closed' if t.stop_closed else 'open'} so far",
                     PASS if both else WAIT))
        for name, a in t.axes.items():
            rows += self._axis_rows(name, a)
        rows += self._mag_rows(t)
        return rows

    def _axis_rows(self, name, a):
        rows = [(f"{name} current sense at 0 A", "1.65 V, offset under 0.10 A",
                 f"offset {a.zero_offset * 1000:+.0f} mA" if a.zero_ok else "offset out of range",
                 PASS if a.zero_ok and abs(a.zero_offset) < 0.1 else FAIL)]
        if a.driver_temp is None:
            rows.append((f"{name} driver thermistor", "10 to 60 °C when cold", a.driver_temp_note, FAIL))
        else:
            rows.append((f"{name} driver thermistor", "10 to 60 °C when cold", f"{a.driver_temp:.1f} °C",
                         PASS if 10 <= a.driver_temp <= 60 else FAIL))
        if a.coil_temp is None:
            rows.append((f"{name} coil thermistor", "10 to 60 °C when cold",
                         "not plugged in" if a.coil_temp_note == "open" else "shorted",
                         WAIT if a.coil_temp_note == "open" else FAIL))
        else:
            rows.append((f"{name} coil thermistor", "10 to 60 °C when cold", f"{a.coil_temp:.1f} °C",
                         PASS if 10 <= a.coil_temp <= 60 else FAIL))
        rows.append((f"{name} driver fault line", "nFAULT high", "high" if a.nfault_ok else "low (fault)",
                     PASS if a.nfault_ok else FAIL))
        for sign, label in ((1, "forward"), (-1, "reverse")):
            rows.append(self._drive_row(name, sign, label))
        return rows

    def _drive_row(self, name, sign, label):
        item = f"{name} bridge {label}"
        expected = "Current follows duty sign, IPROPI within 15 %"
        seen = self.drive[name].get(sign)
        if seen is None:
            return item, expected, f"run a {'positive' if sign > 0 else 'negative'} duty above 0.3 A", WAIT
        duty, current, ipropi = seen
        ok = current * sign > 0 and abs(ipropi - abs(current)) <= 0.15 * abs(current) + 0.05
        return item, expected, f"{duty:+.0f} %: {current:+.2f} A, IPROPI {ipropi:.2f} A", PASS if ok else FAIL

    @staticmethod
    def _mag_rows(t):
        if t.mag_bus == "NONE":
            return [("Magnetometer (RM3100)", "Answers on I2C or SPI", "not found", WAIT)]
        where = f"I2C 0x{t.mag_addr:02X}" if t.mag_bus == "I2C" else "SPI"
        total = sum(b * b for b in t.field_ut) ** 0.5
        return [("Magnetometer (RM3100)", "Answers on I2C or SPI", where, PASS),
                ("Magnetometer data-ready line (PC2)", "Goes high with new data",
                 "seen" if t.mag_drdy else "never high (I2C header only)" if t.mag_bus == "SPI" else "never high",
                 PASS if t.mag_drdy else WAIT if t.mag_bus == "SPI" else FAIL),
                ("Magnetometer reading", "Total field 10 to 1000 µT", f"{total:.1f} µT",
                 PASS if 10 <= total <= 1000 else FAIL)]
