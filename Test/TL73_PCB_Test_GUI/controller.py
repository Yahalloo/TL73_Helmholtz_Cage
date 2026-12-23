# Code for the MCU and GUI system connection

import re
import serial
import serial.tools.list_ports
import time

DEFAULT_PORT = 'COM5'   # used when no ST-LINK is found

# Text lines of the pcb_test_y firmware (used by pcb_test_panel.py)
TEST_STATUS = re.compile(r"(OFF|ON|TRIP|\.\.\.)\s+duty=([+-][\d.]+)% I=([+-][\d.]+)A IPROPI=([+-][\d.]+)A "
                         r"coil=(\S+) drv=(\S+) nFAULT=(\S+) sw=(\S+)$")
TEST_RAW = re.compile(r"B=(?:([+-][\d.]+),([+-][\d.]+),([+-][\d.]+)uT|FAILED\((\d+)\)) "
                      r"raw I=(\d+) zero=(\d+) ipropi=(\d+) coil=(\d+) drv=(\d+)$")

class HelmholtzController:
    def __init__(self):
        # Initialize serial connection with MCU
        self.is_calibrated = False
        self.mcu = None

        self._rx_buffer = b"" #--------#--------#--------#--------#--------#--------#--------
        self.last_data = {"x": 0.0, "y": 0.0, "z": 0.0} #--------#--------#--------#--------#--------
        self.last_command = None #--------#--------#--------#--------#--------#--------#--------
        self._pending_command = None #--------#--------#--------#--------#--------#--------#--------

        # PCB test firmware: latest readings and messages
        self.port = DEFAULT_PORT
        self.test = None
        self.test_raw = None
        self.test_messages = []

        if self.connect():
            time.sleep(2)
        else:
            print("Initial connection failed.")

    # Finds the Nucleo (ST-LINK, USB vendor 0x0483) and opens its COM port
    def connect(self):
        if self.mcu and self.mcu.is_open:
            self.mcu.close()
        self._rx_buffer = b""
        found = [p.device for p in serial.tools.list_ports.comports() if p.vid == 0x0483]
        self.port = found[0] if found else DEFAULT_PORT
        try:
            self.mcu = serial.Serial(self.port, baudrate=115200, timeout=1, write_timeout=1)
            return True
        except (serial.SerialException, OSError) as e:
            print(f"Could not open {self.port}: {e}")
            return False

    # Function that check the MCU connection
    def check_mcu(self):
        if self.mcu and self.mcu.is_open:
            return True
        return False
#--------#--------#--------#--------#--------#--------#--------#--------#--------#--------#--------#--------#--------#--------#--------#--------#--------#--------#--------#--------#--------
    def read_mcu_data(self):
        if not self.mcu or not self.mcu.is_open:
            return self.last_data.copy()

        try:
            available = self.mcu.in_waiting
            if available:
                self._rx_buffer += self.mcu.read(available)
        except (serial.SerialException, OSError) as e:
            print(f"MCU read failed: {e}")
            self.mcu.close()    # cable unplugged: show "Not Connected" instead of old values
            return self.last_data.copy()

        while b"\n" in self._rx_buffer:
            raw_line, self._rx_buffer = self._rx_buffer.split(b"\n", 1)

            try:
                line = raw_line.decode("ascii").strip()

                if line.startswith("CMD:"):
                    self._pending_command = None
                    fields = line[4:].split(",")

                    if len(fields) != 4:
                        raise ValueError("CMD requires four values")

                    b_des, i_cmd, duty1, duty2 = map(float, fields)

                    self.last_command = {
                        "b_des_uT": b_des,
                        "i_cmd_A": i_cmd,
                        "duty1": duty1,
                        "duty2": duty2,
                    }
                    self._pending_command = self.last_command.copy()

                elif line.startswith("MAG:"):
                    command = self._pending_command
                    self._pending_command = None
                    fields = [v.strip() for v in line[4:].split(",")]

                    if fields[0] == "FAILED_TO_READ":
                        if len(fields) != 2:
                            raise ValueError("MAG failure requires a status code")

                        status = int(fields[1])
                        mag_text = f"MAG = FAILED_TO_READ ({status})"

                    else:
                        if len(fields) != 3:
                            raise ValueError("MAG requires three values")

                        x, y, z = map(float, fields)
                        self.last_data = {"x": x, "y": y, "z": z}

                        mag_text = (
                            f"Bx = {x:.12g} uT, "
                            f"By = {y:.12g} uT, "
                            f"Bz = {z:.12g} uT"
                        )

                    if command is not None:
                        print(
                            f"Received: B_des = {command['b_des_uT']:.12g} uT, "
                            f"I_cmd = {command['i_cmd_A']:.12g} A, "
                            f"duty1 = {command['duty1']:.12g}, "
                            f"duty2 = {command['duty2']:.12g}, "
                            f"{mag_text}",
                            flush=True,
                        )

                elif line.startswith("DATA:"):
                    fields = line[5:].split(",")

                    if len(fields) != 3:
                        raise ValueError("DATA requires three values")

                    x, y, z = map(float, fields)
                    self.last_data = {"x": x, "y": y, "z": z}

                else:
                    self.read_test_line(line)

            except (UnicodeDecodeError, ValueError) as e:
                print(f"Invalid MCU message: {raw_line!r}: {e}")

        return self.last_data.copy()
#--------#--------#--------#--------#--------#--------#--------#--------#--------#--------#--------#--------#--------#--------#--------#--------#--------#--------#--------#--------#--------
    # Reads one line of the PCB test firmware
    def read_test_line(self, line):
        if line.startswith(">"):
            self.test_messages.append(line)
            return
        m = TEST_STATUS.match(line)
        if m:
            count = self.test["count"] + 1 if self.test else 1
            self.test = {"state": m[1], "duty": float(m[2]), "I": float(m[3]), "IPROPI": float(m[4]),
                         "coil": m[5], "drv": m[6], "nFAULT": m[7], "sw": m[8],
                         "at": time.monotonic(), "count": count}
            return
        m = TEST_RAW.match(line)
        if m:
            b = None if m[4] else (float(m[1]), float(m[2]), float(m[3]))
            self.test_raw = {"B": b, "status": int(m[4] or 0), "raw_I": int(m[5]), "zero": int(m[6]),
                             "raw_ipropi": int(m[7]), "raw_coil": int(m[8]), "raw_drv": int(m[9])}
            if b:
                self.last_data = {"x": b[0], "y": b[1], "z": b[2]}   # also feeds the field plot

    # Sends one command to the PCB test firmware. "S" (stop) needs no Enter.
    def send_test(self, command):
        if not self.check_mcu():
            return False
        try:
            self.mcu.write(command.encode("ascii") if command == "S" else (command + "\r\n").encode("ascii"))
            return True
        except (serial.SerialException, OSError) as e:
            print(f"MCU write failed: {e}")
            return False

    # Sends the coil magnetic field to the MCU
    def send_values(self, x, y, z):

        # Logic to send the target fields to the MCU via UART/USB
        if not self.mcu:
            return False

        command = f"SET: {x}, {y}, {z}\n"
        self.mcu.write(command.encode('utf-8'))
        print(f"Transmitted: {command.strip()}")
        return True

    # Grabs a CSV file that the user put and extracts the magnetometer values
    def process_dynamic_file(self, filepath):
        # Open the CSV/txt file, parse the trajectory, and send to MCU
        print(f"Processing dynamic profile from: {filepath}")
        return True