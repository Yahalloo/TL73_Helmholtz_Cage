"""Runs the real firmware application code on a simulated board. Needs Linux or macOS with gcc.

    pip install pytest pyserial
    pytest tests
"""

import pytest

from checks import FAIL, PASS, BoardChecks


def test_starts_safe(board):
    t = board.wait(lambda t: t.axes["X"].zero_ok)
    for a in t.axes.values():
        assert a.state == "OFF" and a.trip == "NONE" and a.duty == 0
        assert a.limit == 1.0
        assert abs(a.current) < 0.02
        assert 20 < a.driver_temp < 28 and 20 < a.coil_temp < 28
    assert t.stop_closed and t.led_auto and t.leds == (True, False, False)


@pytest.mark.parametrize("axis,duty", [("X", 10), ("Y", -10), ("Z", 5)])
def test_current_follows_duty_on_one_axis_only(board, axis, duty):
    t = board.turn_on(axis, duty)
    expected = 48 * duty / 100 / 8
    assert t.axes[axis].current == pytest.approx(expected, abs=0.03)
    assert t.axes[axis].ipropi == pytest.approx(abs(expected), abs=0.03)
    assert t.leds == (False, True, False)
    for other in set("XYZ") - {axis}:
        assert t.axes[other].state == "OFF" and abs(t.axes[other].current) < 0.02
        assert "axis is off" in board.send(f"DUTY {other} 5")


def test_disable_ramps_down(board):
    board.turn_on("X", 10)
    board.send("EN X 0")
    t = board.wait(lambda t: t.axes["X"].state == "OFF")
    assert t.axes["X"].trip == "NONE" and abs(t.axes["X"].current) < 0.02


def test_stop_command(board):
    board.turn_on("X", 10)
    board.turn_on("Y", 5)
    board.send("STOP")
    board.wait(lambda t: all(a.state == "OFF" for a in t.axes.values()), timeout=0.3)


def test_stop_switch_trips_and_does_not_restart(board):
    board.turn_on("X", 10)
    board.condition("stop 0")
    t = board.wait(lambda t: t.axes["X"].state == "TRIP")
    assert t.axes["X"].trip == "STOP" and t.leds[2]
    assert "send CLR" in board.send("EN X 1")
    board.condition("stop 1")
    assert board.wait(lambda t: t.stop_closed).axes["X"].state == "TRIP"
    board.send("CLR X")
    assert board.wait(lambda t: t.axes["X"].state == "OFF").axes["X"].duty_set == 0


def test_enable_refused_with_stop_switch_open(board):
    board.wait(lambda t: t.axes["X"].zero_ok)
    board.condition("stop 0")
    board.wait(lambda t: not t.stop_closed)
    assert "stop switch" in board.send("EN X 1")


def test_overcurrent(board):
    board.turn_on("X", 10)                       # 0.6 A with a 1 A limit
    board.send("DUTY X 40")
    t = board.wait(lambda t: t.axes["X"].state == "TRIP")
    assert t.axes["X"].trip == "OVERCURRENT"
    assert 950 < int(board.events[-1].split()[-1]) < 1200


def test_shorted_coil_trips_at_once(board):
    board.condition("load 0 0.2")
    board.turn_on("X")
    board.send("DUTY X 100")
    assert board.wait(lambda t: t.axes["X"].state == "TRIP").axes["X"].trip == "OVERCURRENT"
    assert abs(int(board.events[-1].split()[-1])) < 2500


def test_driver_fault_and_clear_pulse(board):
    board.turn_on("Y", 5)
    board.condition("fault 1")
    t = board.wait(lambda t: t.axes["Y"].state == "TRIP")
    assert t.axes["Y"].trip == "NFAULT" and not t.axes["Y"].nfault_ok
    board.send("CLR Y")
    t = board.wait(lambda t: t.axes["Y"].state == "OFF")
    assert t.axes["Y"].nfault_ok and "EVT CLEARED Y" in board.events


@pytest.mark.parametrize("condition,trip", [
    ("tdrv 0 125", "DRIVER_TEMP"), ("tdrv 0 999", "DRIVER_TEMP"), ("tcoil 0 90", "COIL_TEMP")])
def test_temperature_trips(board, condition, trip):
    board.turn_on("X", 5)
    board.condition(condition)
    assert board.wait(lambda t: t.axes["X"].state == "TRIP").axes["X"].trip == trip
    board.send("CLR X")
    assert "temperature" in board.send("EN X 1")


def test_unplugged_coil_thermistor_is_allowed(board):
    board.condition("tcoil 0 999")
    t = board.turn_on("X", 5)
    assert t.axes["X"].coil_temp is None and t.axes["X"].coil_temp_note == "open"


def test_lost_link_switches_off(board):
    board.turn_on("X", 10)
    board.send("BUZ 1")
    t = board.wait(lambda t: t.axes["X"].state == "TRIP", ping=False)
    assert t.axes["X"].trip == "COMMS"
    board.wait(lambda t: not t.buzzer, ping=False)


def test_bad_commands_do_not_keep_the_outputs_on(board):
    board.turn_on("X", 5)
    for _ in range(14):
        assert board.send("NOISE").startswith("ERR")
        try:
            t = board.wait(lambda t: t.axes["X"].state == "TRIP", timeout=0.15, ping=False)
            break
        except TimeoutError:
            continue
    assert t.axes["X"].trip == "COMMS"


def test_pwm_pins_only_never_enables_the_bridge(board):
    assert board.send("PINS X 1").startswith("OK")
    board.send("DUTY X 50")
    t = board.wait(lambda t: t.axes["X"].duty == 50)
    assert t.axes["X"].state == "PINS" and abs(t.axes["X"].current) < 0.02
    assert "not off" in board.send("EN X 1")


def test_current_zero(board):
    board.wait(lambda t: t.axes["X"].zero_ok)
    board.condition("offset 0 0.08")
    assert board.wait(lambda t: t.axes["X"].current > 0.06)
    board.send("ZERO")
    t = board.wait(lambda t: abs(t.axes["X"].current) < 0.02)
    assert t.axes["X"].zero_offset == pytest.approx(0.08, abs=0.01)
    board.condition("offset 0 2")
    board.send("ZERO")
    board.wait(lambda t: not t.axes["X"].zero_ok)
    assert "offset" in board.send("EN X 1")


@pytest.mark.parametrize("command", [
    "DUTY X 101", "DUTY X nan", "DUTY X", "DUTY X 1e2", "DUTY X 99999999999999999999", "DUTY W 5", "EN X 2", "EN",
    "ILIM X 6", "ILIM X 0", "ILIM X -1", "FREQ 100000", "FREQ 100", "LED", "LED IDLE", "SPARE 2", "BEEP 0",
    "X" * 300])
def test_rejects_bad_input(board, command):
    board.turn_on("X")
    assert board.send(command).startswith("ERR")
    assert board.wait(lambda t: True).axes["X"].duty_set == 0


def test_frequency_only_changes_with_bridges_off(board):
    board.turn_on("X")
    assert "off first" in board.send("FREQ 10000")
    board.send("STOP")
    assert board.send("FREQ 10000").startswith("OK")
    board.wait(lambda t: t.pwm_hz == 10000)


def test_panel_outputs(board):
    for command in ("FAN 1", "LED FAULT 1", "SPARE 1", "BUZ 1"):
        assert board.send(command).startswith("OK")
    t = board.wait(lambda t: t.fan)
    assert t.leds[2] and not t.led_auto and t.buzzer and t.spare_mode == "1" and t.spare_high
    for command in ("FAN 0", "LED AUTO", "SPARE IN", "BUZ 0", "BEEP 150"):
        assert board.send(command).startswith("OK")
    board.wait(lambda t: t.buzzer and not t.fan and t.led_auto)
    board.wait(lambda t: not t.buzzer)


@pytest.mark.parametrize("bus,name", [("i2c", "I2C"), ("spi", "SPI")])
def test_magnetometer(board, bus, name):
    board.condition("mag none")
    board.wait(lambda t: t.mag_bus == "NONE")
    board.condition(f"mag {bus}")
    t = board.wait(lambda t: t.mag_bus == name and t.mag_samples > 3)
    assert t.mag_drdy
    assert t.field_ut == pytest.approx((17.2, -4.1, -49.6), abs=0.2)


def test_board_checks(board):
    checks = BoardChecks()
    checks.update(board.turn_on("X", 10))
    board.send("DUTY X -10")
    board.wait(lambda t: t.axes["X"].duty == -10)
    checks.update(board.wait(lambda t: t.axes["X"].current < -0.55))
    result = {row[0]: row[3] for row in checks.rows()}
    assert result["X bridge forward"] == result["X bridge reverse"] == PASS
    assert FAIL not in result.values()
