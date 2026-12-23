import subprocess
import sys
import tempfile
import time
from pathlib import Path

import pytest
import serial

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "gui"))
from protocol import parse_telemetry  # noqa: E402


@pytest.fixture(scope="session")
def sim_program():
    out = Path(tempfile.mkdtemp()) / "sim_board"
    app = ROOT / "firmware" / "app"
    subprocess.run(["gcc", "-std=gnu11", "-Wall", "-Wextra", "-Werror", "-g", "-fsanitize=address,undefined",
                    f"-I{app}", app / "app.c", app / "rm3100.c", ROOT / "tests" / "sim_board.c", "-lm", "-o", out],
                   check=True)
    return out


class Board:
    """Talks to the firmware application code running on the simulated board."""

    def __init__(self, program):
        self.process = subprocess.Popen([program], stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=True)
        self.port = self.process.stdout.readline().strip()
        self.serial = serial.Serial(self.port, 115200, timeout=0.05)
        self.pending, self.events, self.telemetry = b"", [], None

    def condition(self, text):
        self.process.stdin.write(text + "\n")
        self.process.stdin.flush()
        time.sleep(0.01)

    def _lines(self):
        self.pending += self.serial.read(self.serial.in_waiting or 1)
        *lines, self.pending = self.pending.split(b"\n")
        for raw in lines:
            line = raw.decode().strip()
            if line.startswith("TLM "):
                self.telemetry = parse_telemetry(line)
            elif line.startswith("EVT "):
                self.events.append(line)
            yield line

    def send(self, command):
        """Send a command and return its OK or ERR reply."""
        self.serial.write((command + "\n").encode())
        end = time.monotonic() + 2
        while time.monotonic() < end:
            for line in self._lines():
                if line.startswith(("OK", "ERR")):
                    return line
        raise TimeoutError(command)

    def wait(self, condition, timeout=3.0, ping=True):
        """Wait until condition(telemetry) holds, sending PING the way the GUI does."""
        end = time.monotonic() + timeout
        next_ping = 0.0
        while time.monotonic() < end:
            if ping and time.monotonic() > next_ping:
                self.serial.write(b"PING\n")
                next_ping = time.monotonic() + 0.3
            for line in self._lines():
                if line.startswith("TLM ") and condition(self.telemetry):
                    return self.telemetry
        raise TimeoutError(f"last telemetry: {self.telemetry}")

    def turn_on(self, axis, duty=0, limit=None):
        self.wait(lambda t: t.axes[axis].zero_ok)
        if limit:
            assert self.send(f"ILIM {axis} {limit}").startswith("OK")
        assert self.send(f"EN {axis} 1").startswith("OK")
        self.wait(lambda t: t.axes[axis].state == "ON")
        if duty:
            assert self.send(f"DUTY {axis} {duty}").startswith("OK")
            self.wait(lambda t: t.axes[axis].duty == duty and t.axes[axis].state == "ON")
            return self.wait(lambda t: t.axes[axis].state == "ON")
        return self.telemetry

    def close(self):
        self.serial.close()
        self.process.stdin.close()
        assert self.process.wait(timeout=5) == 0, "the simulator reported a memory or arithmetic error"


@pytest.fixture
def board(sim_program):
    b = Board(sim_program)
    yield b
    b.close()
