# PCB test panel for the GUI. Works with the pcb_test_y firmware (Y axis only).
# The firmware checks every command and limit itself; this panel only sends
# the short text commands and shows what comes back.

import csv
import time
from datetime import datetime

from PyQt5.QtCore import Qt
from PyQt5.QtGui import QFont, QKeySequence
from PyQt5.QtWidgets import (QDoubleSpinBox, QFileDialog, QGridLayout, QGroupBox, QLabel,
                             QPlainTextEdit, QPushButton, QShortcut)

STATE_COLOURS = {"OFF": "#6c7086", "ON": "#2e9e44", "TRIP": "#d03030", "...": "#c08000"}
BAD = "color: #d03030; font-weight: bold;"
FIELDS = ["time_s", "state", "duty_pct", "I_A", "IPROPI_A", "coil_C", "drv_C", "nFAULT", "switch",
          "Bx_uT", "By_uT", "Bz_uT", "raw_I", "zero", "raw_ipropi", "raw_coil", "raw_drv"]


class PCBTestPanel(QGroupBox):
    def __init__(self, backend, parent=None):
        super().__init__("PCB test (Y axis)", parent)
        self.backend = backend
        self.records = []
        self.start = time.monotonic()
        self.last_count = 0
        self.setFixedWidth(400)
        grid = QGridLayout(self)

        # State and STOP
        self.state = QLabel("NO DATA")
        self.state.setFont(QFont("Arial", 16, QFont.Bold))
        self.state.setAlignment(Qt.AlignCenter)
        grid.addWidget(self.state, 0, 0, 1, 2)
        self.stop_button = QPushButton("STOP (Esc)")
        self.stop_button.setMinimumHeight(48)
        self.stop_button.setStyleSheet("background-color: #d03030; color: white; font-weight: bold; font-size: 16px;")
        self.stop_button.clicked.connect(lambda: self.send("S"))
        grid.addWidget(self.stop_button, 0, 2, 1, 2)
        esc = QShortcut(QKeySequence(Qt.Key_Escape), self)
        esc.setContext(Qt.ApplicationShortcut)
        esc.activated.connect(lambda: self.send("S"))

        # Commands
        self.lamp_button = self.button("Lamp test", "L", grid, 1, 0)
        self.fan_on_button = self.button("Fan on", "F1", grid, 1, 1)
        self.fan_off_button = self.button("Fan off", "F0", grid, 1, 2)
        self.connect_button = QPushButton("Reconnect")
        self.connect_button.clicked.connect(self.reconnect)
        grid.addWidget(self.connect_button, 1, 3)
        self.on_button = self.button("Driver ON", "E1", grid, 2, 0, 1, 4)

        grid.addWidget(QLabel("Duty (open loop)"), 3, 0, 1, 2)
        self.duty = self.spin(30, 1, 1, " %")
        grid.addWidget(self.duty, 3, 2)
        self.duty_button = QPushButton("Set")
        self.duty_button.clicked.connect(lambda: self.send(f"D{self.duty.value():.1f}"))
        grid.addWidget(self.duty_button, 3, 3)

        grid.addWidget(QLabel("Current (closed loop)"), 4, 0, 1, 2)
        self.current = self.spin(1, 0.1, 2, " A")
        grid.addWidget(self.current, 4, 2)
        self.current_button = QPushButton("Set")
        self.current_button.clicked.connect(lambda: self.send(f"I{self.current.value():.2f}"))
        grid.addWidget(self.current_button, 4, 3)

        # Readings
        self.value = {}
        names = [("duty", "Duty"), ("I", "Coil current (INA240)"), ("IPROPI", "Coil current (IPROPI)"),
                 ("coil", "Coil temperature"), ("drv", "Driver temperature"), ("nFAULT", "Driver fault pin"),
                 ("sw", "Stop switch"), ("B", "Magnetometer"), ("zero", "Current sensor zero")]
        for k, (key, text) in enumerate(names):
            grid.addWidget(QLabel(text), 5 + k, 0, 1, 2)
            self.value[key] = QLabel("-")
            self.value[key].setTextInteractionFlags(Qt.TextSelectableByMouse)
            grid.addWidget(self.value[key], 5 + k, 2, 1, 2)

        # Messages from the board, and saving
        self.log = QPlainTextEdit()
        self.log.setReadOnly(True)
        self.log.setMaximumBlockCount(500)
        grid.addWidget(self.log, 15, 0, 1, 4)
        self.save_button = QPushButton("Save test readings (CSV)")
        self.save_button.clicked.connect(self.save)
        grid.addWidget(self.save_button, 16, 0, 1, 4)
        self.refresh()

    def button(self, text, command, grid, *place):
        b = QPushButton(text)
        b.clicked.connect(lambda: self.send(command))
        grid.addWidget(b, *place)
        return b

    def spin(self, limit, step, decimals, unit):
        s = QDoubleSpinBox()
        s.setRange(-limit, limit)
        s.setSingleStep(step)
        s.setDecimals(decimals)
        s.setSuffix(unit)
        return s

    def note(self, text):
        self.log.appendPlainText(f"{datetime.now():%H:%M:%S}  {text}")

    def send(self, command):
        if self.backend.send_test(command):
            self.note(f"sent {command}")
        else:
            self.note(f"NOT SENT ({command}): no connection to the board")

    def reconnect(self):
        self.note("connected to " + self.backend.port if self.backend.connect() else "connection failed")

    # Called by the GUI timer, 10 times a second
    def refresh(self):
        for text in self.backend.test_messages:
            self.note(text)
        self.backend.test_messages.clear()

        t = self.backend.test
        fresh = self.backend.check_mcu() and t is not None and time.monotonic() - t["at"] < 1.6
        self.duty_button.setEnabled(fresh and t["state"] == "ON")
        self.current_button.setEnabled(fresh and t["state"] == "ON")
        self.on_button.setEnabled(fresh and t["state"] in ("OFF", "TRIP"))
        self.lamp_button.setEnabled(fresh and t["state"] in ("OFF", "TRIP"))
        if not fresh:                       # never show old numbers as if they were live
            self.state.setText("NO DATA")
            self.state.setStyleSheet("background-color: #45475a; color: white; padding: 8px;")
            for v in self.value.values():
                v.setText("-")
                v.setStyleSheet("")
            return

        self.state.setText({"...": "WAIT"}.get(t["state"], t["state"]))
        self.state.setStyleSheet(f"background-color: {STATE_COLOURS[t['state']]}; color: white; padding: 8px;")
        self.show_value("duty", f"{t['duty']:+.1f} %")
        self.show_value("I", f"{t['I']:+.3f} A")
        self.show_value("IPROPI", f"{t['IPROPI']:.3f} A")
        for key in ("coil", "drv"):
            words = {"none": "not connected", "SHORT": "SHORTED"}
            self.show_value(key, words.get(t[key], t[key].lstrip("+").replace("C", " °C")), t[key] in words)
        self.show_value("nFAULT", "ok" if t["nFAULT"] == "ok" else "FAULT (low)", t["nFAULT"] != "ok")
        self.show_value("sw", t["sw"], t["sw"] != "closed")
        raw = self.backend.test_raw
        if raw is not None:
            if raw["B"] is None:
                self.show_value("B", f"FAILED (status {raw['status']})", True)
            else:
                self.show_value("B", "{:.1f}, {:.1f}, {:.1f} µT".format(*raw["B"]))
            self.show_value("zero", f"{raw['zero']} (2048 ± 100)", abs(raw["zero"] - 2048) > 100)

        if t["count"] != self.last_count:   # one record per reading from the board
            self.last_count = t["count"]
            b = (raw and raw["B"]) or ("", "", "")
            counts = [raw[k] for k in ("raw_I", "zero", "raw_ipropi", "raw_coil", "raw_drv")] if raw else [""] * 5
            self.records.append([round(t["at"] - self.start, 2), t["state"], t["duty"], t["I"], t["IPROPI"],
                                 t["coil"].strip("+C"), t["drv"].strip("+C"), t["nFAULT"], t["sw"], *b, *counts])

    def show_value(self, key, text, bad=False):
        self.value[key].setText(text)
        self.value[key].setStyleSheet(BAD if bad else "")

    def save(self):
        if not self.records:
            self.note("nothing to save yet")
            return
        name = f"pcb_test_{datetime.now():%Y%m%d_%H%M%S}.csv"
        path, _ = QFileDialog.getSaveFileName(self, "Save test readings", name, "CSV Files (*.csv)")
        if path:
            self.write_csv(path)
            self.note(f"saved {len(self.records)} readings to {path}")

    def write_csv(self, path):
        with open(path, "w", newline="", encoding="utf-8") as f:
            w = csv.writer(f)
            w.writerow(FIELDS)
            w.writerows(self.records)
