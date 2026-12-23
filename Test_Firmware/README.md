# TL-73 coil driver PCB V2.0: test firmware and GUI

Test every part of the board from a PC: the three coil drivers, current sensing, thermistors, magnetometer,
stop switch, panel LEDs, fan, buzzer and spare pin. The firmware runs on the NUCLEO-G474RE under the board and
talks to the GUI over the Nucleo's own USB cable.

This is bench-test firmware. It sets PWM duty directly and has no closed-loop current or field control.

![GUI connected to a simulated board](gui/screenshot.png)

*The screenshot shows the GUI connected to a simulated board, not to real hardware.*

## Status

The firmware has not run on a real board yet. It has been checked in two ways on a PC: the application code with
the GUI on a simulated board (`tests/`), and the compiled image in a processor emulator to check the pin, PWM, ADC
and watchdog setup. Follow the first power-up steps below in order.

## Install

1. **Flash the Nucleo.** Plug in its USB cable and copy `firmware/release/TL73_V2_test_fw.bin` onto the USB drive
   that appears. STM32CubeProgrammer works too (address `0x08000000`).
2. **Install the GUI** (Python 3.9 or newer):

   ```
   cd Test_Firmware/gui
   pip install -r requirements.txt
   python tl73_test_gui.py
   ```
3. Pick the STLink COM port, which is listed first, and press **Connect**.

## First power-up

1. **USB only, no 48 V.** Set Nucleo jumper JP5 to the ST-LINK 5 V position. Connect the GUI and open the
   **Board checks** tab. The 3.3 V supply, current-sense zero, thermistor and nFAULT rows should pass.
   - Press and release the stop switch. Without a switch, use a jumper plug on J204.
   - Light each panel LED.
   - The fan and buzzer need the 5 V rail, so they do nothing yet.
2. **PWM signals, still no 48 V.** Press **PWM pins only** on an axis, set a duty and look at its two test points.
   The driver stays asleep. For positive duty, A is constantly high and B is pulsed low; negative duty swaps them.

   | Axis | A | B |
   |---|---|---|
   | X | TP5, PA9 | TP6, PA11 |
   | Y | TP7, PA10 | TP8, PA8 |
   | Z | TP9, PC6 | TP10, PC7 |
3. **Low supply voltage.** Unplug USB, move JP5 to E5V and connect a bench supply at 12 V with a low current limit.
   Check polarity first, because the input has no reverse protection. Turn the supply on, then plug USB back in. Test
   the fan and buzzer.
4. **One coil at a time.** Connect a coil or a power resistor. Press **Enable driver**, set 10 % duty, then −10 %.
   Raise the duty until the current passes 0.3 A in each direction so the bridge rows in **Board checks** can pass.
5. **48 V.** Repeat step 4 for each axis. The trip limit starts at 1.0 A, so raise it for higher currents.

Type the supply voltage into the **Supply** box. The board has no sensor on the 48 V rail, so the coil voltage shown
is duty × this number. Measure the rail itself at U1202.

nFAULT also reads OK when the 48 V is missing, so it does not prove that a driver has power. Coil current does.

## What the firmware protects

| Condition | Result |
|---|---|
| Stop switch open | All live axes trip. Closing it does not restart them. |
| Coil current above the trip limit for 5 ms, or 1.5 times the limit at once | Axis trips |
| IPROPI above 1.25 times the limit plus 0.3 A for 5 ms | Axis trips, in case the INA240 reads low |
| Driver nFAULT low | Axis trips. **Clear trip** sends the 30 µs reset pulse. |
| Driver thermistor at 120 °C, open or shorted | Axis trips (120 °C is from the schematic; the GUI warns at 85 °C) |
| Coil thermistor at 80 °C, or shorted | Axis trips (**80 °C is our choice**, no design file gives a limit). Unplugged is allowed. |
| No command from the PC for 1.5 s | All live axes trip. The GUI sends one every 0.4 s. |
| Firmware hangs | The watchdog resets the STM32 within about 0.5 s and the drivers go to sleep |

Duty changes at 50 % per second. The trip limit can be set from 0.1 to 4.4 A, the DRV8262 DC rating in this mode at
85 °C ambient. All of these numbers are in `firmware/app/config.h`.

These are test aids and do not replace the stop switch, a fuse or the supply current limit.

## Serial protocol

115200 baud, 8N1, one command per line. Every command gets `OK ...` or `ERR ...: reason`.

| Command | Action |
|---|---|
| `EN X 1` / `EN X 0` | Wake the X driver / ramp down and sleep |
| `DUTY X -12.5` | Set duty in percent, −100 to 100. Positive drives coil + to coil −. |
| `PINS X 1` | PWM on the pins only, driver asleep |
| `ILIM X 2.5` | Trip limit in A |
| `CLR X` | Clear a trip |
| `STOP` | All bridges off at once |
| `ZERO` | Take the present current readings as 0 A (bridges must be off) |
| `FREQ 20000` | PWM frequency, 5000 to 50000 Hz (bridges must be off) |
| `FAN 1`, `BUZ 1`, `BEEP 200` | Fan, buzzer, beep in ms |
| `LED RUN 1`, `LED AUTO` | Set a panel LED (IDLE, RUN, FAULT), or let them follow the board state |
| `SPARE IN`, `SPARE 0`, `SPARE 1` | Spare pin PB4 |
| `MAG` | Search for the RM3100 again on SPI and I2C (it also searches every 2 s while none is found) |
| `ID`, `HELP`, `PING` | Version, command list, keep-alive |

The board sends a `TLM` line ten times a second and `EVT` lines when something trips or clears. All values are
integers. Current is in mA, voltage in mV, temperature in 0.1 °C, duty in 0.01 % and field in nT. 9999 means an open
thermistor and −9999 a shorted one.

```
TLM ms= vdda= mcu= run=<stop switch closed> freq=
    X=state,trip,duty_set,duty,current,peak,ipropi,nfault,limit,driver_temp,coil_temp,
      isense_mV,ipropi_mV,driver_ntc_mV,coil_ntc_mV,zero_offset,zero_ok   (same for Y= and Z=)
    mag=bus,address,drdy_seen,Bx,By,Bz,samples
    io=fan,buzzer,led_auto,idle,run,fault,spare_mode,spare_level
```

## Build and test

Building needs CMake, Ninja and the Arm GNU toolchain (`arm-none-eabi-gcc`) on the path:

```
cd Test_Firmware/firmware
cmake --preset nucleo
cmake --build --preset nucleo        # makes build/TL73_V2_test_fw.bin
```

The tests need Linux or macOS with gcc. They run `firmware/app` and the GUI against `tests/sim_board.c`:

```
pip install pytest -r gui/requirements.txt
pytest tests
```

| Folder | Contents |
|---|---|
| `firmware/app` | Test application, limits and RM3100 driver. No STM32 code, so it also runs on a PC. |
| `firmware/board` | Pins, clocks, ADC, PWM and serial for the NUCLEO-G474RE |
| `firmware/Drivers` | Unmodified ST and Arm files, with their licences |
| `gui` | PyQt5 GUI |
