# PCB V2.0 bench test, Y axis

Firmware: `pcb_test_y.slx`. It only ever wakes the Y driver; X and Z stay asleep.

## Commands

| Type | What it does |
|---|---|
| `L` | Lamp test: yellow, green, red LED, buzzer, fan (7 s, driver off) |
| `F1` / `F0` | Fan on / off |
| `E1` | Wake the Y driver, 0 V on the coil |
| `D10` | 10 % duty, open loop. Negative = other direction. Limit 30 % |
| `I0.5` | 0.5 A, closed loop. Negative = other direction. Limit 1 A |
| `S` | **STOP. Works at once, without Enter** |

Press Enter after every command except `S`. The driver also stops by itself for: stop switch
open, nFAULT low, more than 2 A, coil above 45 C, driver above 90 C, or 2 minutes without a
command. The text says which one. `E1` starts again.

An unplugged coil thermistor shows `coil=none` and does **not** stop the test, so plug it in
before running the coil for long.

## Before you start

- [ ] Open `pcb_test_y.slx`, set `Vsupply` at the top of the `Test_Control` block to your supply
      (48 now). Then Hardware tab > **Build, Deploy & Start**.
- [ ] Start the test GUI (a copy of the team GUI with a "PCB test" panel on the right). It finds the
      Nucleo's COM port by itself:

```powershell
cd $HOME\Desktop\TL73_PCB_Test_GUI; python main_gui.py
```

      The buttons send the commands above: Driver ON = `E1`, Set = `D` or `I`, red button or **Esc** =
      `S`. "Save test readings" writes everything to a CSV file. Do not use Submit under Static
      Testing: the test firmware takes it as a stop.
- [ ] Without the GUI, a plain terminal works too. Use one or the other, not both at once
      (change COM5 if needed):

```powershell
python -m serial.tools.miniterm COM5 115200 --echo --eol CRLF
```

- [ ] Fit the stop switch on J204, or a jumper across it.
- [ ] With everything unpowered, measure with a multimeter: no short from +48V to GND (U1202),
      from E5V to GND (U1204), or from 3V3 to GND.
- [ ] Coil disconnected.

## 1. USB only, no 48 V

Nucleo jumper JP5 in its normal USB position. Two lines arrive every 0.5 s.

| Check | Expect | If not |
|---|---|---|
| [ ] Text arrives | `OFF  duty=+0.0% ...` | COM port, or the Nucleo is not flashed |
| [ ] `L` | Three LEDs, one second each. No fan or buzzer yet: they need the 48 V input | LED plug polarity (J203, J207, J208) |
| [ ] Current sensor at rest | `zero=` 2048 +-100, `I=` about 0 | INA240 U701, its 3V3 |
| [ ] `coil=` with the thermistor on J1001 | Room temperature. Rises when held | `none` = open, `SHORT` = shorted |
| [ ] `drv=` | Room temperature | TH1402, R1402 |
| [ ] Stop switch | `sw=closed`, changes to `sw=OPEN` | J204 wiring |
| [ ] `nFAULT=ok` | ok | R401 pull-up |
| [ ] Magnetometer on J1301 | `B=` three numbers. Total of Earth's field is roughly 50 uT. They change when the sensor is turned | `FAILED`: cable order, breakout not in I2C mode, address not 0x21 |
| [ ] `E1`, `D10`, scope on **TP7** and **TP8** | TP7 stays at 3.3 V. TP8 pulses low 5 us every 50 us (20 kHz) | TP7 = PWM_A, TP8 = PWM_B |
| [ ] `D-10` | TP7 and TP8 swap | |
| [ ] `S` | Both 0 V | |

## 2. 48 V on, coil still disconnected

The input has **no reverse-polarity protection**: check the polarity twice. Use an inline fuse
and set the supply's current limit low (about 0.3 A).

- [ ] Switch on. U1202 shows the supply voltage, U1204 shows 5 V. Supply current stays small.
- [ ] `L` again: now the buzzer beeps and the fan runs.
- [ ] `E1`: both coil terminals (CN1205 and CN1206) are at the supply voltage. `nFAULT=ok`.
- [ ] `D10`: CN1205 stays high. CN1206 pulses low 5 us every 50 us.
- [ ] `D-10`: the two swap. `S`: driver off.
- [ ] Nothing gets warm.

## 3. Coil connected, open loop

**Switch off before connecting the coil, and never unplug it while the driver is on.**
Measure the coil first: about 9.8 ohm. Connect it to CN1205 (+) and CN1206 (-), and its
thermistor to J1001. Raise the supply limit to about 1 A.

Expected current = duty x supply / resistance. At 48 V and 9.8 ohm:

| Type | Expect `I=` | Measured `I=` | `IPROPI=` | `B=` |
|---|---|---|---|---|
| `E1` | 0 A | | | |
| `D5` | +0.25 A | | | |
| `D10` | +0.49 A | | | |
| `D20` | +0.98 A | | | |
| `D-10` | -0.49 A | | | |

- [ ] `I=` has the same sign as the duty. **If it is reversed, do not use the `I` command.** Tell
      me: the sign has to be changed in the firmware first.
- [ ] `IPROPI=` is close to the size of `I=` (it is always positive, and less exact below 1 A).
- [ ] A clamp meter or a multimeter in series agrees with `I=`.
- [ ] By design the field changes by about 46 uT per ampere at the centre of the coil pair.
      `D10` should move the reading along the coil axis by about 22 uT, and `D-10` the other way.
      Write down which magnetometer axis moves, and in which direction.

## 4. Closed loop

- [ ] `E1`, then `I0.2`, `I0.5`, `I1`, `I-0.5`: `I=` settles on the command within a second.
- [ ] Steady reading, no oscillation or loud noise from the coil.

## 5. Safety stops

- [ ] At `D5`, open the stop switch: current goes to 0, the red LED lights, one beep,
      `TRIP: stop switch opened`.
- [ ] `E1` with the switch still open: `REFUSED`. Close it, `E1` works again.
- [ ] At `D5`, press `S`: stops at once.
- [ ] At `D5`, press the black reset button on the Nucleo: the current stops and stays off.

## Not covered by this test

X and Z drivers and sensors, currents above 1.5 A, the SPI magnetometer connector (J1302), the
spare connector (J205), long heat runs, and the GUI with the v2 firmware.
