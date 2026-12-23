"""Clicks through the real GUI, connected to the firmware application code on a simulated board."""

import csv
import os
import time

import pytest

os.environ.setdefault("QT_QPA_PLATFORM", "offscreen")
pytest.importorskip("PyQt5")
from PyQt5.QtWidgets import QApplication  # noqa: E402

import tl73_test_gui as gui  # noqa: E402


@pytest.fixture
def window(board):
    app = QApplication.instance() or QApplication(["test"])
    app.setStyleSheet(gui.STYLE)
    w = gui.MainWindow(board.port)
    w.show()
    w.app = app
    w.board = board
    yield w
    w.close()


def until(window, condition, timeout=4.0):
    end = time.monotonic() + timeout
    while time.monotonic() < end:
        window.app.processEvents()
        if window.telemetry and condition(window.telemetry):
            return window.telemetry
        time.sleep(0.005)
    raise TimeoutError(window.telemetry)


def test_drive_a_coil_and_stop(window):
    until(window, lambda t: t.axes["X"].zero_ok)
    x = window.axes["X"]
    assert not x.duty_set.isEnabled()
    x.enable.click()
    until(window, lambda t: t.axes["X"].state == "ON")
    x.duty.setValue(12)
    x.duty_set.click()
    until(window, lambda t: t.axes["X"].current > 0.7)
    assert x.values["Coil voltage (calc.)"].text() == "+5.76 V"
    x.duty_zero.click()
    until(window, lambda t: abs(t.axes["X"].current) < 0.02)
    x.duty.setValue(-12)
    x.duty_set.click()
    until(window, lambda t: t.axes["X"].current < -0.7)
    window.send("STOP")
    until(window, lambda t: t.axes["X"].state == "OFF")


def test_pings_keep_the_board_alive_and_closing_stops_it(window):
    until(window, lambda t: t.axes["Y"].zero_ok)
    window.axes["Y"].enable.click()
    until(window, lambda t: t.axes["Y"].state == "ON")
    start = window.telemetry.ms
    t = until(window, lambda t: t.ms > start + 2500)
    assert t.axes["Y"].state == "ON"
    window.close()
    t = window.board.wait(lambda t: t.ms > start + 2700, ping=False)
    assert t.axes["Y"].state == "OFF" and t.axes["Y"].trip == "NONE"


def test_trip_is_shown_and_cleared(window):
    until(window, lambda t: t.axes["Z"].zero_ok)
    window.axes["Z"].enable.click()
    until(window, lambda t: t.axes["Z"].state == "ON")
    window.board.condition("stop 0")
    until(window, lambda t: t.axes["Z"].state == "TRIP")
    assert window.axes["Z"].state_label.text() == "TRIP: STOP"
    assert "OPEN" in window.stop_label.text()
    window.board.condition("stop 1")
    until(window, lambda t: t.stop_closed)
    window.axes["Z"].clear.click()
    until(window, lambda t: t.axes["Z"].state == "OFF")


def test_panel_buttons(window):
    until(window, lambda t: t.axes["X"].zero_ok)
    window.fan.click()
    window.led_buttons["FAULT"].click()
    until(window, lambda t: t.fan and t.leds[2] and not t.led_auto)
    window.led_auto.click()
    window.fan.click()
    until(window, lambda t: not t.fan and t.led_auto)


def test_limit_frequency_and_recording(window, tmp_path):
    until(window, lambda t: t.axes["X"].zero_ok)
    window.axes["X"].limit.setValue(2.5)
    window.axes["X"].limit_set.click()
    window.freq.setValue(15000)
    window.freq_set.click()
    window.start_recording(tmp_path / "log.csv")
    until(window, lambda t: t.axes["X"].limit == 2.5 and t.pwm_hz == 15000)
    until(window, lambda t, n=window.telemetry.ms: t.ms > n + 500)
    window.stop_recording()
    rows = list(csv.reader(open(tmp_path / "log.csv", encoding="utf-8-sig")))
    assert len(rows) > 4 and all(len(r) == len(rows[0]) for r in rows)


def test_board_going_quiet_is_noticed(window):
    until(window, lambda t: t.axes["X"].zero_ok)
    window.board.process.send_signal(19)       # SIGSTOP: the port stays open but nothing arrives
    end = time.monotonic() + 3
    while window.telemetry and time.monotonic() < end:
        window.app.processEvents()
        time.sleep(0.01)
    text = window.link_label.text()
    window.board.process.send_signal(18)
    assert text == "NO DATA FROM BOARD"
    assert not window.axes["X"].enable.isEnabled()
    until(window, lambda t: True)
    assert window.link_label.text() == "CONNECTED"
