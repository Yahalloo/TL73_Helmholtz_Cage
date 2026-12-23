"""TL-73 coil driver PCB V2.0: hardware test GUI.

Run:  python tl73_test_gui.py            (pick the Nucleo's COM port and press Connect)
      python tl73_test_gui.py --port COM5
"""

import argparse
import csv
import sys
import time
from collections import deque

import pyqtgraph as pg
import serial
from PyQt5.QtCore import Qt, QThread, QTimer, pyqtSignal
from PyQt5.QtGui import QColor, QKeySequence
from PyQt5.QtWidgets import (
    QAbstractSpinBox, QApplication, QComboBox, QDoubleSpinBox, QFileDialog, QFormLayout, QGridLayout, QGroupBox,
    QHBoxLayout, QHeaderView, QLabel, QLineEdit, QMainWindow, QPlainTextEdit, QPushButton, QShortcut,
    QSpinBox, QTableWidget, QTableWidgetItem, QTabWidget, QVBoxLayout, QWidget,
)
from serial.tools import list_ports

from checks import FAIL, MANUAL, PASS, BoardChecks
from protocol import AXES, parse_telemetry

BAUD = 115200
PING_MS = 400            # the firmware switches everything off after 1.5 s without a command
STALE_S = 1.0
HISTORY_S = 60
DRIVER_WARN_C = 85       # from the schematic
COIL_WARN_C = 60

SURFACE, PANEL, LINE = "#1e1e2e", "#181825", "#45475a"
TEXT, MUTED = "#efefef", "#a6adc8"
AXIS_COLOR = {"X": "#338ced", "Y": "#e76624", "Z": "#00a888"}
GOOD, WARN, BAD = "#0aac23", "#fbb315", "#dc3c3d"

STYLE = f"""
QWidget {{ background: {SURFACE}; color: {TEXT}; font-size: 13px; }}
QGroupBox {{ border: 1px solid {LINE}; border-radius: 6px; margin-top: 16px; padding: 6px; font-weight: 600; }}
QGroupBox::title {{ subcontrol-origin: margin; left: 10px; padding: 0 4px; }}
QPushButton {{ background: #313244; border: 1px solid {LINE}; border-radius: 4px; padding: 5px 10px; }}
QPushButton:hover {{ background: #45475a; }}
QPushButton:checked {{ background: #1b64be; border-color: #338ced; }}
QPushButton:disabled {{ color: #6c7086; background: #232334; }}
QPushButton#stop {{ background: {BAD}; font-size: 16px; font-weight: 700; padding: 10px 26px; }}
QPushButton#stop:hover {{ background: #b92c2d; }}
QLineEdit, QComboBox, QSpinBox, QDoubleSpinBox, QPlainTextEdit, QTableWidget {{
    background: {PANEL}; border: 1px solid {LINE}; border-radius: 4px; padding: 3px; }}
QHeaderView::section {{ background: #313244; border: none; padding: 4px; }}
QTabBar::tab {{ background: #313244; padding: 6px 14px; border-top-left-radius: 4px; border-top-right-radius: 4px; }}
QTabBar::tab:selected {{ background: #1b64be; }}
QLabel#muted {{ color: {MUTED}; }}
"""


class SerialReader(QThread):
    """Reads lines in the background. Writing happens directly from the GUI thread."""

    line = pyqtSignal(str)
    lost = pyqtSignal(str)

    def __init__(self, port):
        super().__init__()
        self.serial = serial.Serial(port, BAUD, timeout=0.1, write_timeout=0.5)
        self._running = True

    def run(self):
        pending = b""
        while self._running:
            try:
                pending += self.serial.read(self.serial.in_waiting or 1)
            except (serial.SerialException, OSError, TypeError) as error:
                if self._running:
                    self.lost.emit(str(error))
                return
            *lines, pending = pending.split(b"\n")
            for raw in lines:
                self.line.emit(raw.decode("ascii", "replace").strip())

    def send(self, text):
        self.serial.write((text + "\n").encode("ascii", "replace"))

    def close(self):
        self._running = False
        self.wait(1000)
        self.serial.close()


def muted(text):
    label = QLabel(text)
    label.setObjectName("muted")
    return label


def badge(label, text, color):
    label.setText(text)
    label.setStyleSheet(f"background: {color}; color: white; border-radius: 4px; padding: 3px 8px; font-weight: 700;")


def temperature_text(value, note, warn_at):
    if value is None:
        return ("not plugged in" if note == "open" else "shorted"), WARN
    return f"{value:.1f} °C", WARN if value >= warn_at else TEXT


class AxisPanel(QGroupBox):
    STATE = {
        "OFF": ("OFF", "#585b70"), "PINS": ("PWM PINS ONLY", "#1b64be"), "WAKE": ("WAKING", "#1b64be"),
        "ON": ("ON", GOOD), "RAMPDOWN": ("RAMPING DOWN", "#1b64be"), "CLEARING": ("CLEARING", "#1b64be"),
    }

    def __init__(self, name, send, supply_voltage):
        super().__init__(f"Coil {name}")
        self.name, self.send, self.supply_voltage = name, send, supply_voltage
        self.state = "OFF"

        self.state_label = QLabel()
        self.current = QLabel("–")
        self.current.setStyleSheet("font-size: 30px; font-weight: 700;")
        self.enable = QPushButton("Enable driver")
        self.enable.clicked.connect(lambda: send(f"EN {name} {0 if self.state in ('ON', 'WAKE') else 1}"))
        self.pins = QPushButton("PWM pins only")
        self.pins.setToolTip("PWM on the test points with the driver asleep. No coil current. Safe without 48 V.")
        self.pins.clicked.connect(lambda: send(f"PINS {name} {0 if self.state == 'PINS' else 1}"))
        self.clear = QPushButton("Clear trip")
        self.clear.clicked.connect(lambda: send(f"CLR {name}"))

        self.duty = QDoubleSpinBox(decimals=1, minimum=-100, maximum=100, singleStep=1, suffix=" %")
        self.duty_set = QPushButton("Set")
        self.duty_set.clicked.connect(lambda: send(f"DUTY {name} {self.duty.value():.1f}"))
        self.duty_zero = QPushButton("0 %")
        self.duty_zero.clicked.connect(self._zero_duty)
        self.limit = QDoubleSpinBox(decimals=2, minimum=0.1, maximum=4.4, singleStep=0.1, value=1.0, suffix=" A")
        self.limit_set = QPushButton("Set")
        self.limit_set.clicked.connect(lambda: send(f"ILIM {name} {self.limit.value():.2f}"))

        self.duty.lineEdit().returnPressed.connect(self.duty_set.click)
        self.limit.lineEdit().returnPressed.connect(self.limit_set.click)

        head = QHBoxLayout()
        head.addWidget(self.current, 1)
        head.addWidget(self.state_label, 0, Qt.AlignRight | Qt.AlignVCenter)
        buttons = QHBoxLayout()
        for b in (self.enable, self.pins, self.clear):
            buttons.addWidget(b)
        inputs = QGridLayout()
        inputs.addWidget(QLabel("Duty"), 0, 0)
        inputs.addWidget(self.duty, 0, 1)
        inputs.addWidget(self.duty_set, 0, 2)
        inputs.addWidget(self.duty_zero, 0, 3)
        inputs.addWidget(QLabel("Trip limit"), 1, 0)
        inputs.addWidget(self.limit, 1, 1)
        inputs.addWidget(self.limit_set, 1, 2)
        inputs.setColumnStretch(1, 1)

        self.values = {}
        table = QGridLayout()
        table.setVerticalSpacing(2)
        rows = ("Peak current", "Driver IPROPI", "Duty now", "Coil voltage (calc.)", "Trip limit in use",
                "Driver temp.", "Coil temp.", "nFAULT", "ISENSE pin", "IPROPI pin", "Driver NTC pin", "Coil NTC pin")
        for i, key in enumerate(rows):
            self.values[key] = QLabel("–")
            col = 0 if i < 8 else 2
            table.addWidget(muted(key), i % 8, col)
            table.addWidget(self.values[key], i % 8, col + 1)
        table.setColumnStretch(1, 1)
        table.setColumnStretch(3, 1)

        layout = QVBoxLayout(self)
        layout.addLayout(head)
        layout.addLayout(buttons)
        layout.addLayout(inputs)
        layout.addLayout(table)
        layout.addStretch(1)
        self.set_connected(False)

    def _zero_duty(self):
        self.duty.setValue(0)
        self.send(f"DUTY {self.name} 0")

    def set_connected(self, connected):
        if connected:
            return
        for w in (self.enable, self.pins, self.clear, self.duty_set, self.duty_zero, self.limit_set):
            w.setEnabled(False)
        badge(self.state_label, "NO DATA", "#585b70")

    def show_value(self, key, text, color=TEXT):
        self.values[key].setText(text)
        self.values[key].setStyleSheet(f"color: {color};")

    def update_from(self, a, stop_closed):
        self.state = a.state
        text, color = self.STATE.get(a.state, (a.state, BAD))
        if a.state == "TRIP":
            text, color = f"TRIP: {a.trip.replace('_', ' ')}", BAD
        badge(self.state_label, text, color)

        on = a.state in ("ON", "WAKE")
        self.enable.setText("Disable driver" if on else "Enable driver")
        self.enable.setEnabled(on or (a.state == "OFF" and stop_closed))
        self.pins.setText("Stop PWM pins" if a.state == "PINS" else "PWM pins only")
        self.pins.setEnabled(a.state in ("OFF", "PINS"))
        self.clear.setEnabled(a.state == "TRIP")
        self.duty_set.setEnabled(on or a.state == "PINS")
        self.duty_zero.setEnabled(on or a.state == "PINS")
        self.limit_set.setEnabled(True)

        self.current.setText(f"{a.current:+.3f} A")
        self.show_value("Peak current", f"{a.peak:+.3f} A")
        self.show_value("Driver IPROPI", f"{a.ipropi:.3f} A")
        self.show_value("Duty now", f"{a.duty:+.1f} %")
        volts = a.duty / 100 * self.supply_voltage() if a.live else 0.0
        self.show_value("Coil voltage (calc.)", f"{volts:+.2f} V")
        self.show_value("Trip limit in use", f"{a.limit:.2f} A")
        self.show_value("Driver temp.", *temperature_text(a.driver_temp, a.driver_temp_note, DRIVER_WARN_C))
        self.show_value("Coil temp.", *temperature_text(a.coil_temp, a.coil_temp_note, COIL_WARN_C))
        self.show_value("nFAULT", "OK" if a.nfault_ok else "LOW (fault)", TEXT if a.nfault_ok else BAD)
        self.show_value("ISENSE pin", f"{a.v_isense:.3f} V")
        self.show_value("IPROPI pin", f"{a.v_ipropi:.3f} V")
        self.show_value("Driver NTC pin", f"{a.v_driver_ntc:.3f} V")
        self.show_value("Coil NTC pin", f"{a.v_coil_ntc:.3f} V")


class LivePlot(QWidget):
    """Scrolling plot with a legend and a hover line that lists the values under the mouse."""

    def __init__(self, title, unit, series):
        super().__init__()
        self.title, self.unit, self.series = title, unit, series
        self.head = QLabel()
        self.plot = pg.PlotWidget(background=PANEL)
        self.plot.showGrid(x=False, y=True, alpha=0.15)
        self.plot.setLabel("bottom", "seconds")
        self.plot.setMouseEnabled(x=False, y=False)
        self.plot.setMenuEnabled(False)
        self.plot.hideButtons()
        self.plot.setXRange(-HISTORY_S, 0, padding=0)
        legend = self.plot.addLegend(offset=(6, 4), labelTextColor=TEXT, colCount=3)
        legend.setBrush(QColor(PANEL))
        self.curves = {}
        for name, color, dashed in series:
            pen = pg.mkPen(color, width=2, style=Qt.DashLine if dashed else Qt.SolidLine)
            self.curves[name] = self.plot.plot([], [], pen=pen, name=name, connect="finite")
        self.cursor = pg.InfiniteLine(angle=90, pen=pg.mkPen(MUTED, width=1))
        self.cursor.hide()
        self.plot.addItem(self.cursor, ignoreBounds=True)
        self.plot.scene().sigMouseMoved.connect(self._hover)
        layout = QVBoxLayout(self)
        layout.setContentsMargins(0, 0, 0, 0)
        layout.addWidget(self.head)
        layout.addWidget(self.plot)
        self.times, self.data, self.hover_x = [], {}, None
        self._write_head()

    def leaveEvent(self, event):
        self.hover_x = None
        self.cursor.hide()
        self._write_head()

    def _hover(self, position):
        if not self.plot.sceneBoundingRect().contains(position):
            return
        self.hover_x = self.plot.getPlotItem().vb.mapSceneToView(position).x()
        self._write_head()

    def _write_head(self):
        text = f"<b>{self.title}</b> ({self.unit})"
        if self.hover_x is not None and self.times:
            i = min(range(len(self.times)), key=lambda k: abs(self.times[k] - self.hover_x))
            self.cursor.setPos(self.times[i])
            self.cursor.show()
            values = [f"{n} {self.data[n][i]:.2f}" for n, _, _ in self.series if self.data[n][i] == self.data[n][i]]
            text += f" &nbsp; at {self.times[i]:.1f} s: " + ", ".join(values)
        self.head.setText(text)

    def set_data(self, times, data):
        self.times, self.data = times, data
        for name, curve in self.curves.items():
            curve.setData(times, data[name])
        if self.hover_x is not None:
            self._write_head()


class MainWindow(QMainWindow):
    def __init__(self, port=None):
        super().__init__()
        self.setWindowTitle("TL-73 coil driver PCB V2.0 test")
        self.resize(1560, 980)
        self.reader = None
        self.telemetry = None
        self.last_seen = 0.0
        self.checks = BoardChecks()
        self.history = deque()
        self.log_file = self.log_writer = None

        self.plots = {
            "current": LivePlot("Coil current", "A", [(a, AXIS_COLOR[a], False) for a in AXES]),
            "temperature": LivePlot("Temperature, solid = driver, dashed = coil", "°C",
                                    [(f"{a} driver", AXIS_COLOR[a], False) for a in AXES]
                                    + [(f"{a} coil", AXIS_COLOR[a], True) for a in AXES]),
            "field": LivePlot("Magnetic field", "µT", [(f"B{a.lower()}", AXIS_COLOR[a], False) for a in AXES]),
        }
        side = self._build_side()          # first, because the axis panels read the supply voltage field
        self.axes = {a: AxisPanel(a, self.send, lambda: self.supply.value()) for a in AXES}

        axes_row = QHBoxLayout()
        for panel in self.axes.values():
            axes_row.addWidget(panel, 1)
        left = QVBoxLayout()
        left.addLayout(axes_row)
        left.addWidget(self._build_tabs(), 1)
        body = QHBoxLayout()
        body.addLayout(left, 1)
        body.addWidget(side)
        root = QWidget()
        layout = QVBoxLayout(root)
        layout.addLayout(self._build_top())
        layout.addLayout(body, 1)
        self.setCentralWidget(root)
        for box in root.findChildren(QAbstractSpinBox):
            box.setButtonSymbols(QAbstractSpinBox.NoButtons)

        QShortcut(QKeySequence("Esc"), self, activated=lambda: self.send("STOP"))
        self.ping = QTimer(self, interval=PING_MS, timeout=lambda: self.send("PING"))
        self.refresh = QTimer(self, interval=250, timeout=self._refresh)
        self.refresh.start()
        self.refresh_ports()
        self._show_disconnected()
        if port:
            self.port.setEditText(port)
            self.toggle_connection()

    # ------------------------------------------------------------ layout

    def _build_top(self):
        self.port = QComboBox(editable=True, minimumWidth=260)
        rescan = QPushButton("Rescan", clicked=self.refresh_ports)
        self.connect_button = QPushButton("Connect", clicked=self.toggle_connection)
        self.link_label = QLabel()
        self.stop_label = QLabel()
        stop = QPushButton("STOP ALL (Esc)", clicked=lambda: self.send("STOP"))
        stop.setObjectName("stop")
        row = QHBoxLayout()
        for w in (QLabel("Port"), self.port, rescan, self.connect_button, self.link_label):
            row.addWidget(w)
        row.addStretch(1)
        row.addWidget(self.stop_label)
        row.addWidget(stop)
        return row

    def _build_side(self):
        side = QWidget()
        side.setFixedWidth(330)
        layout = QVBoxLayout(side)
        layout.setContentsMargins(0, 0, 0, 0)

        box = QGroupBox("System")
        form = QFormLayout(box)
        self.vdda, self.mcu_temp = QLabel("–"), QLabel("–")
        form.addRow(muted("3.3 V analog supply"), self.vdda)
        form.addRow(muted("STM32 temperature"), self.mcu_temp)
        self.supply = QDoubleSpinBox(decimals=1, minimum=0, maximum=51, value=48.0, suffix=" V")
        self.supply.setToolTip("Type the bench supply reading. The board has no sensor on the 48 V rail, "
                               "so this is only used to work out the coil voltage.")
        form.addRow(muted("Supply (typed in)"), self.supply)
        self.freq = QSpinBox(minimum=5000, maximum=50000, singleStep=1000, value=20000, suffix=" Hz")
        self.freq_set = QPushButton("Set", clicked=lambda: self.send(f"FREQ {self.freq.value()}"))
        self.freq_now = QLabel("–")
        row = QHBoxLayout()
        row.addWidget(self.freq, 1)
        row.addWidget(self.freq_set)
        form.addRow(muted("PWM frequency"), row)
        form.addRow(muted("Frequency in use"), self.freq_now)
        self.zero = QPushButton("Zero the current sensors", clicked=lambda: self.send("ZERO"))
        form.addRow(self.zero)
        layout.addWidget(box)

        box = QGroupBox("Panel LEDs, fan, buzzer, spare pin")
        grid = QGridLayout(box)
        self.led_buttons = {}
        for i, name in enumerate(("IDLE", "RUN", "FAULT")):
            b = QPushButton(name, checkable=True)
            b.clicked.connect(lambda on, n=name: self.send(f"LED {n} {int(on)}"))
            self.led_buttons[name] = b
            grid.addWidget(b, 0, i)
        self.led_auto = QPushButton("LEDs follow the board state", checkable=True,
                                    clicked=lambda: self.send("LED AUTO"))
        grid.addWidget(self.led_auto, 1, 0, 1, 3)
        self.fan = QPushButton("Fan", checkable=True)
        self.fan.clicked.connect(lambda on: self.send(f"FAN {int(on)}"))
        beep = QPushButton("Beep", clicked=lambda: self.send("BEEP 200"))
        self.buzzer = QPushButton("Buzzer on", checkable=True)
        self.buzzer.clicked.connect(lambda on: self.send(f"BUZ {int(on)}"))
        for i, b in enumerate((self.fan, beep, self.buzzer)):
            grid.addWidget(b, 2, i)
        grid.addWidget(muted("Spare PB4"), 3, 0)
        self.spare = QComboBox()
        self.spare.addItems(["Input", "Output low", "Output high"])
        self.spare.activated.connect(lambda i: self.send("SPARE " + ("IN", "0", "1")[i]))
        grid.addWidget(self.spare, 3, 1)
        self.spare_level = QLabel("–")
        grid.addWidget(self.spare_level, 3, 2)
        layout.addWidget(box)

        box = QGroupBox("Magnetometer (RM3100)")
        form = QFormLayout(box)
        self.mag_bus = QLabel("–")
        form.addRow(muted("Found on"), self.mag_bus)
        self.field_labels = [QLabel("–") for _ in range(4)]
        for name, label in zip(("Bx", "By", "Bz", "Total"), self.field_labels):
            form.addRow(muted(name), label)
        self.mag_search = QPushButton("Search again", clicked=lambda: self.send("MAG"))
        form.addRow(self.mag_search)
        layout.addWidget(box)

        self.log_button = QPushButton("Record to CSV…", checkable=True, clicked=self.toggle_recording)
        layout.addWidget(self.log_button)
        layout.addStretch(1)
        self.command_widgets = [self.freq_set, self.zero, *self.led_buttons.values(), self.led_auto,
                                self.fan, beep, self.buzzer, self.spare, self.mag_search, self.log_button]
        return side

    def _build_tabs(self):
        tabs = QTabWidget()
        plots = QWidget()
        row = QHBoxLayout(plots)
        for p in self.plots.values():
            row.addWidget(p, 1)
        tabs.addTab(plots, "Live plots")

        page = QWidget()
        layout = QVBoxLayout(page)
        self.check_table = QTableWidget(0, 4)
        self.check_table.setHorizontalHeaderLabels(["Item", "Expected", "Measured", "Result"])
        self.check_table.horizontalHeader().setSectionResizeMode(QHeaderView.Stretch)
        self.check_table.verticalHeader().hide()
        self.check_table.setEditTriggers(QTableWidget.NoEditTriggers)
        self.manual_items = []
        for item, expected in MANUAL:
            tick = QTableWidgetItem("tick when seen")
            tick.setFlags(Qt.ItemIsUserCheckable | Qt.ItemIsEnabled)
            tick.setCheckState(Qt.Unchecked)
            self.manual_items.append((item, expected, tick))
        layout.addWidget(self.check_table)
        layout.addWidget(QPushButton("Save results…", clicked=self.save_checks))
        tabs.addTab(page, "Board checks")

        page = QWidget()
        layout = QVBoxLayout(page)
        self.console = QPlainTextEdit(readOnly=True, maximumBlockCount=2000)
        self.command = QLineEdit(placeholderText="Type a command, for example HELP, and press Enter")
        self.command.returnPressed.connect(self._send_typed)
        layout.addWidget(self.console)
        layout.addWidget(self.command)
        tabs.addTab(page, "Messages")
        self.tabs = tabs
        return tabs

    # ------------------------------------------------------------ connection

    def refresh_ports(self):
        self.port.clear()
        ports = sorted(list_ports.comports(), key=lambda p: p.vid != 0x0483)   # ST-LINK first
        for p in ports:
            self.port.addItem(f"{p.device}  {p.description}", p.device)

    def _selected_port(self):
        i = self.port.currentIndex()
        if i >= 0 and self.port.currentText() == self.port.itemText(i):
            return self.port.itemData(i)
        return self.port.currentText().strip()

    def toggle_connection(self):
        if self.reader:
            self.disconnect_board("Disconnected")
            return
        name = self._selected_port()
        if not name:
            self.log("No port selected. Plug in the Nucleo and press Rescan.")
            return
        try:
            self.reader = SerialReader(name)
        except (serial.SerialException, OSError, ValueError) as error:
            self.reader = None
            badge(self.link_label, "COULD NOT OPEN PORT", BAD)
            self.log(f"Could not open {name}: {error}")
            return
        self.checks = BoardChecks()
        self.history.clear()
        self.last_seen = 0.0
        self.reader.line.connect(self.on_line)
        self.reader.lost.connect(lambda why: self.disconnect_board(f"Connection lost: {why}"))
        self.reader.start()
        self.connect_button.setText("Disconnect")
        badge(self.link_label, "WAITING FOR BOARD", "#1b64be")
        self.log(f"Opened {name}")
        self.send("ID")
        self.ping.start()

    def disconnect_board(self, message):
        if not self.reader:
            return
        self.ping.stop()
        reader, self.reader = self.reader, None
        try:
            reader.send("STOP")
        except (serial.SerialException, OSError):
            pass                            # the board switches off by itself after 1.5 s
        reader.close()
        self.stop_recording()
        self.log(message)
        self._show_disconnected()

    def _show_disconnected(self):
        self.telemetry = None
        self.connect_button.setText("Connect")
        badge(self.link_label, "NOT CONNECTED", "#585b70")
        self._set_live(False)

    def _set_live(self, live):
        for panel in self.axes.values():
            panel.set_connected(live)
        for w in self.command_widgets:
            w.setEnabled(live)
        if not live:
            badge(self.stop_label, "STOP SWITCH: NO DATA", "#585b70")

    def send(self, text):
        if not self.reader:
            return
        if text != "PING":
            self.log(f"> {text}")
        try:
            self.reader.send(text)
        except (serial.SerialException, OSError) as error:
            self.disconnect_board(f"Connection lost: {error}")

    def _send_typed(self):
        text = self.command.text().strip()
        if text:
            self.send(text)
            self.command.clear()

    def closeEvent(self, event):
        self.disconnect_board("Closed")
        event.accept()

    # ------------------------------------------------------------ incoming data

    def log(self, text):
        self.console.appendPlainText(f"{time.strftime('%H:%M:%S')}  {text}")

    def on_line(self, line):
        if not self.reader:
            return
        if not line.startswith("TLM "):
            if line and line != "OK PING":
                self.log(line)
            return
        try:
            t = parse_telemetry(line)
        except (ValueError, KeyError, IndexError):
            self.log(f"Damaged line ignored: {line[:80]}")
            return
        if self.telemetry is None:
            badge(self.link_label, "CONNECTED", GOOD)
            self._set_live(True)
            for name, panel in self.axes.items():
                panel.limit.setValue(t.axes[name].limit)
            self.freq.setValue(t.pwm_hz)
        self.telemetry = t
        self.last_seen = time.monotonic()
        self.checks.update(t)
        self.history.append(t)
        while (t.ms - self.history[0].ms) > HISTORY_S * 1000 or self.history[0].ms > t.ms:
            self.history.popleft()
        self._show_telemetry(t)
        self._record(t)

    def _show_telemetry(self, t):
        for name, panel in self.axes.items():
            panel.update_from(t.axes[name], t.stop_closed)
        if t.stop_closed:
            badge(self.stop_label, "STOP SWITCH: CLOSED (RUN)", GOOD)
        else:
            badge(self.stop_label, "STOP SWITCH: OPEN (STOPPED)", BAD)
        self.vdda.setText(f"{t.vdda:.3f} V")
        self.mcu_temp.setText(f"{t.mcu_temp:.1f} °C")
        self.freq_now.setText(f"{t.pwm_hz} Hz")
        for button, on in zip(self.led_buttons.values(), t.leds):
            button.setChecked(on)
        self.led_auto.setChecked(t.led_auto)
        self.fan.setChecked(t.fan)
        self.buzzer.setChecked(t.buzzer)
        if not self.spare.view().isVisible():
            self.spare.setCurrentIndex(("IN", "0", "1").index(t.spare_mode))
        self.spare_level.setText("reads high" if t.spare_high else "reads low")
        if t.mag_bus == "NONE":
            self.mag_bus.setText("not found")
            for label in self.field_labels:
                label.setText("–")
        else:
            self.mag_bus.setText(f"I2C, address 0x{t.mag_addr:02X}" if t.mag_bus == "I2C" else "SPI")
            total = sum(b * b for b in t.field_ut) ** 0.5
            for label, value in zip(self.field_labels, (*t.field_ut, total)):
                label.setText(f"{value:+.2f} µT" if label is not self.field_labels[3] else f"{value:.2f} µT")

    def _refresh(self):
        """Slower work: plots, the check table and noticing that the board went quiet."""
        if self.telemetry and time.monotonic() - self.last_seen > STALE_S:
            self.telemetry = None
            self._set_live(False)
            badge(self.link_label, "NO DATA FROM BOARD", BAD)
            self.log("No data from the board for 1 s")
        if not self.history:
            return
        if self.tabs.currentIndex() == 0:
            self._draw_plots()
        elif self.tabs.currentIndex() == 1:
            self._draw_checks()

    def _draw_plots(self):
        h, nan = list(self.history), float("nan")
        times = [(t.ms - h[-1].ms) / 1000 for t in h]
        self.plots["current"].set_data(times, {a: [t.axes[a].current for t in h] for a in AXES})
        temps = {}
        for a in AXES:
            temps[f"{a} driver"] = [nan if t.axes[a].driver_temp is None else t.axes[a].driver_temp for t in h]
            temps[f"{a} coil"] = [nan if t.axes[a].coil_temp is None else t.axes[a].coil_temp for t in h]
        self.plots["temperature"].set_data(times, temps)
        self.plots["field"].set_data(times, {
            f"B{a.lower()}": [nan if t.mag_bus == "NONE" else t.field_ut[i] for t in h] for i, a in enumerate(AXES)})

    def _draw_checks(self):
        rows = self.checks.rows()
        table = self.check_table
        if table.rowCount() != len(rows) + len(self.manual_items):
            for r in range(table.rowCount()):          # keep the tick items alive while rows change
                item = table.item(r, 3)
                if any(item is m[2] for m in self.manual_items):
                    table.takeItem(r, 3)
            table.setRowCount(len(rows) + len(self.manual_items))
            for r, (item, expected, tick) in enumerate(self.manual_items, start=len(rows)):
                table.setItem(r, 0, QTableWidgetItem(item))
                table.setItem(r, 1, QTableWidgetItem(expected))
                table.setItem(r, 2, QTableWidgetItem("look or listen"))
                table.setItem(r, 3, tick)
        symbol = {PASS: ("✓ PASS", GOOD), FAIL: ("✗ FAIL", BAD)}
        for r, row in enumerate(rows):
            for c, text in enumerate(row):
                color = TEXT
                if c == 3:
                    text, color = symbol.get(text, ("… not tested yet", MUTED))
                item = QTableWidgetItem(text)
                item.setForeground(QColor(color))
                table.setItem(r, c, item)

    # ------------------------------------------------------------ files

    def save_checks(self):
        rows = self.checks.rows()
        if not rows:
            return
        path, _ = QFileDialog.getSaveFileName(self, "Save board checks",
                                              time.strftime("board_checks_%Y%m%d_%H%M.csv"), "CSV (*.csv)")
        if not path:
            return
        with open(path, "w", newline="", encoding="utf-8-sig") as f:
            w = csv.writer(f)
            w.writerow(["Item", "Expected", "Measured", "Result"])
            w.writerows(rows)
            for item, expected, tick in self.manual_items:
                w.writerow([item, expected, "checked by eye", "PASS" if tick.checkState() == Qt.Checked else "WAIT"])
        self.log(f"Saved {path}")

    def toggle_recording(self):
        if self.log_file:
            self.stop_recording()
            return
        path, _ = QFileDialog.getSaveFileName(self, "Record telemetry",
                                              time.strftime("telemetry_%Y%m%d_%H%M.csv"), "CSV (*.csv)")
        if path:
            self.start_recording(path)
        self.log_button.setChecked(self.log_file is not None)

    def start_recording(self, path):
        self.log_file = open(path, "w", newline="", encoding="utf-8-sig")
        self.log_writer = csv.writer(self.log_file)
        header = ["time_s", "stop_closed", "vdda_V", "mcu_C"]
        for a in AXES:
            header += [f"{a}_{n}" for n in ("state", "trip", "duty_pct", "current_A", "peak_A", "ipropi_A",
                                            "driver_C", "coil_C", "nfault_ok")]
        self.log_writer.writerow(header + ["Bx_uT", "By_uT", "Bz_uT"])
        self.log_button.setText("Stop recording")

    def stop_recording(self):
        if self.log_file:
            self.log(f"Saved {self.log_file.name}")
            self.log_file.close()
        self.log_file = self.log_writer = None
        self.log_button.setText("Record to CSV…")
        self.log_button.setChecked(False)

    def _record(self, t):
        if not self.log_writer:
            return
        row = [t.ms / 1000, int(t.stop_closed), t.vdda, t.mcu_temp]
        for a in t.axes.values():
            row += [a.state, a.trip, a.duty, a.current, a.peak, a.ipropi,
                    "" if a.driver_temp is None else a.driver_temp, "" if a.coil_temp is None else a.coil_temp,
                    int(a.nfault_ok)]
        self.log_writer.writerow(row + (list(t.field_ut) if t.mag_bus != "NONE" else ["", "", ""]))


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--port", help="connect to this port at start, for example COM5")
    args = parser.parse_args()
    app = QApplication(sys.argv[:1])
    app.setStyleSheet(STYLE)
    window = MainWindow(args.port)
    window.show()
    sys.exit(app.exec_())


if __name__ == "__main__":
    main()
