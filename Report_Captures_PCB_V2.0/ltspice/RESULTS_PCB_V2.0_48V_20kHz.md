# LTspice results, PCB V2.0 (DRV8262, 48 V, 20 kHz)

Run on 3 December 2026 with LTspice 24.1.4 in batch mode. Decks, logs and scripts: `Simulation/V2.0_DRV8262_48V/`.
All numbers: `results_PCB_V2.0_48V_20kHz.json` in this folder. The 30 V and 34 V decks and results (PCB V1.0, DRV8873S) are unchanged.

"held" = one side of the bridge held, the other switched. "uni" = unipolar, both sides switching.

## Model values

| Quantity | Value | Source |
|---|---|---|
| Driver | DRV8262, single H-bridge mode, DDW package | TI SLVSFV5C |
| Rds(on) per FET | 25 mOhm at 25 C, x1.5 = 37.5 mOhm hot | p. 10 (HS 43, LS 40 mOhm at 150 C) |
| Edge time | 110 ns (349 V/us at 48 V) | p. 10 |
| Dead time | 300 ns | p. 10 |
| RthJA | 22.2 C/W, 30 C ambient, still air | p. 8 |
| Quiescent loss | 0.41 W (8.5 mA at 48 V) | electrical characteristics |
| Duty limit | 96 % at 20 kHz (2 us minimum pulse) | model |
| Coil pair L (X / Y / Z) | 18.9 / 20.3 / 21.6 mH | recalculated from Rev B geometry, with mutual coupling (`scripts/coil_inductance_revB.py`) |
| Coil pair R warm, 40 C | 9.92 / 10.53 / 11.1 Ohm | TL73_M2_Design Table 8 |
| Current for 100 uT net | 2.47 / 2.46 / 3.27 A | TL73_M2_Design Table 8 |
| Lead / winding parasitics | 1 uH per lead, 400 pF winding, 200 pF to ground | estimates |

## Per axis, warm Rev B coils at the 100 uT current (held / uni)

| Quantity | X | Y | Z |
|---|---|---|---|
| Duty needed | 52 % | 55 % | 77 % |
| Bridge voltage needed at the duty limit | 26.0 V | 27.5 V | 38.5 V |
| Current reached | 2.47 A | 2.46 A | 3.27 A |
| Field from the pair | 120 uT | 113 uT | 138 uT |
| Reversal, time to 90 % | 5.5 ms | 5.6 ms | 5.7 ms |
| Ripple p-p | 31.8 / 16.0 mA | 29.3 / 14.8 mA | 20.1 / 10.2 mA |
| Driver loss | 0.76 / 1.05 W | 0.75 / 1.04 W | 1.20 / 1.57 W |
| Junction estimate | 56 / 62 C | 56 / 62 C | 66 / 74 C |
| Supply current | 1.28 A | 1.35 A | 2.50 A |
| Coil power | 61 W | 64 W | 119 W |
| Largest current (duty 96 %) | 4.55 A, 221 uT | 4.29 A, 196 uT | 4.07 A, 171 uT |
| Headroom over the 100 uT current | +84 % | +74 % | +25 % |

All three axes at 100 uT: 5.13 A from 48 V, 2.7 W in the three drivers, 243 W in the coils.
Z at 51 V: 1.24 / 1.74 W, 67 / 78 C.

## Old against new (8 Ohm, 21.0 mH, 3.12 A comparison model, held / uni)

| Quantity | V1.0, 30 V, 10 kHz | V1.0, 34 V, 20 kHz | V2.0, 48 V, 20 kHz |
|---|---|---|---|
| Time to 90 % | 7.5 / 7.4 ms | 7.3 / 7.0 ms | 7.6 / 7.6 ms |
| Ripple p-p | 17.5 / 10.4 mA | 16.5 / 12.5 mA | 28.5 / 14.9 mA |
| Driver loss | 2.70 / 3.21 W | 3.45 / 4.74 W | 1.11 / 1.53 W |
| Junction estimate | 108 / 123 C | 129 / 165 C | 64 / 73 C |

DRV8262 at 48 V against frequency: 10 kHz 60 / 64 C, 20 kHz 64 / 73 C, 100 kHz 96 / 145 C (2.57 / 4.78 W). 3.12 A is held at all three.

Rev B Z axis at 3.27 A: V1.0 at 34 V reached 2.81 A (118 uT, needed 39.9 V, 114 C). V2.0 reaches 3.27 A (138 uT) at 77 % duty, 66 C.

## Other cases

- Current limit, 6.49 A into 2 Ohm: 4.04 / 4.92 W, 129 / 148 C. No thermal margin in still air.
- Ringing at the Z coil terminals (estimated parasitics, no HF loss in the model): no snubber +96.9 / -45.2 V peaks at 5.0 MHz; PCB snubbers (33 Ohm + 470 pF) no change; coil snubber 68 Ohm + 1.5 nF: +61.5 / -20.2 V, settled in about 0.5 us, 91 mW. Driver pins stay within the rails. V1.0 at 34 V had +3.3 / -7.6 V of ringing.
- Stop, rail rise (4 x 330 uF, supply cannot sink, cold coils): Z alone 49.2 V; X+Y+Z at 100 uT currents 50.6 V (53.5 V from 51 V); largest currents 54.2 V (57.6 V from 51 V); Z at the 6.49 A limit 53.7 V; all three at 6.49 A from 51 V: 62.3 V with the TVS taking 5.1 A, 0.40 J (above 60 V operating, below 70 V absolute maximum).

## Numbers that differ between sources

| Item | Values found | Used |
|---|---|---|
| Pair inductance X / Y / Z | 17.5 / 18.8 / 20.1 mH (design document Table 8); 18.9 / 20.3 / 21.6 mH recalculated with mutual coupling; 21.0 mH for Z in the 30 V and 34 V runs | 18.9 / 20.3 / 21.6 mH |
| Z coil resistance | 8 Ohm (30 V and 34 V reports); 10.33 Ohm cold, 11.1 Ohm warm (design document, table prints 11.14) | 11.1 Ohm warm |
| Design current | 3.12 A (schematic notes, earlier reports); 2.47 / 2.46 / 3.27 A for 100 uT net | 2.47 / 2.46 / 3.27 A |
| Rail rise on stop, 100 uT | 51.3 V by hand (design-document L, no losses); 51.6 V by hand (recalculated L); 50.6 V simulated | 50.6 V |
| Driver thermistor shutdown | 120 C (schematic); 100 C (30 V report, Appendix A4) | 120 C |

## Files

- Decks: `sim_A_reversal_*`, `sim_B_reversal_48V_100kHz`, `sim_C_snubber_*`, `sim_D_steady_*` (17 .asc), `sim_E_stop_rail_rise_48V.net`, with their .log files. The .raw files are not kept (about 2 GB).
- Figures here: fig1 (reversal, comparison model), fig2 (steady state), fig3 (ringing, comparison model), fig4 (junction against frequency), fig7 (reversal X Y Z), fig8 (ripple X Y Z), fig9 (junction X Y Z), fig10 (Z ringing), fig11 (stop rail rise).
- The sim A and B logs show "Current not found" for the .meas lines: the numbers for those runs were taken from the waveform files instead.
