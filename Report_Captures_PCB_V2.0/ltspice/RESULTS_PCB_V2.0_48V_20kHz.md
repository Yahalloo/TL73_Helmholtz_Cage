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
- Ringing at the Z coil terminals: superseded by the "Ringing audit" section below. The numbers that follow in this line are the first run, an undamped upper bound and not a prediction (estimated parasitics, no HF loss in the model): no snubber +96.9 / -45.2 V peaks at 5.0 MHz; PCB snubbers (33 Ohm + 470 pF) no change; coil snubber 68 Ohm + 1.5 nF: +61.5 / -20.2 V, settled in about 0.5 us, 91 mW. Driver pins stay within the rails. V1.0 at 34 V had +3.3 / -7.6 V of ringing.
- Stop, rail rise (4 x 330 uF, supply cannot sink, cold coils): Z alone 49.2 V; X+Y+Z at 100 uT currents 50.6 V (53.5 V from 51 V); largest currents 54.2 V (57.6 V from 51 V); Z at the 6.49 A limit 53.7 V; all three at 6.49 A from 51 V: 62.3 V with the TVS taking 5.1 A, 0.40 J (above 60 V operating, below 70 V absolute maximum).

## Ringing audit and snubber design (added 3 December 2026, decks sim_F1 / F2 / F3)

The 97 V peak of the first run was questioned and the model was audited.

- What was wrong: the ringing loop (2 uH of leads, 500 pF at the coil end, 5.0 MHz, sqrt(L/C) = 63 Ohm) had only 2 mOhm of loss, so Q was about 500. A lossless LC hit by an edge of about half its period rings to nearly twice the step and never decays, and each edge added to the remains of the last one.
- Probe point: across the coil terminals. One terminal to ground: -24 to +81 V in the first model. Driver pins: -0.8 to 47.8 V in every case (clamped by the body diodes).
- Edge: datasheet 110 ns; model 108 ns rising, 52 ns falling (the falling edge is pessimistic). DRV8873S model: 490 / 230 ns. Overshoot with nominal damping: 4.8 V at 220 ns, 11.8 V at 110 ns, 25.0 V at 55 ns.
- PCB V1.0 at the same probe, same lossless model, 34 V: peak 35.6 V, ringing 2.4 V (rising) and 6 V (falling), Q of several hundred.
- Corrected model: loss in series with the winding capacitance (nominal 30 Ohm, low 10, high 100: skin and proximity loss of the turns that carry the HF current) and AC resistance of each lead (0.4 Ohm nominal, 0.2 / 0.8). Order-of-magnitude estimates.

| Case (no snubber) | Peak, rising edge | Overshoot rising / falling | Settled within 5 % |
|---|---|---|---|
| First model, no HF loss | 96.9 V (long run), 87.6 V (short run) | 39.5 / 31.3 V, no decay | never |
| Low damping | 63.0 V | 15.4 / 34.8 V | 1.6 us |
| Nominal damping | 59.4 V | 11.8 / 26.6 V | 0.5 us |
| High damping | 54.3 V | 6.6 / 14.4 V | 0.14 us |
| Nominal, small parasitics (0.5 uH, 150 pF) | 52.7 V | 5.1 / 12.5 V | 0.24 us |
| Nominal, large parasitics (2 uH, 1000 pF) | 71.1 V | 23.5 / 28.0 V | 0.9 us |

Realistic expectation: 55 to 70 V peak across the coil terminals, gone within about 1 us. Nothing is at risk (driver pins do not see it; cable, jacks and wire enamel are rated far higher).

Snubber (RC across the coil terminals): R near sqrt(L/C) = 63 Ohm, C = 3 to 4 times the parasitic C. Swept R = 33 to 150 Ohm and C = 1 to 4.7 nF for small / nominal / large parasitics (105 runs). The optimum is flat: 56 to 100 Ohm with 2.2 to 3.3 nF. Chosen: 68 Ohm + 2.2 nF.

| Quantity | No snubber | 68 Ohm + 2.2 nF at the coil |
|---|---|---|
| Overshoot rising / falling, nominal | 11.8 / 26.6 V | 13.5 V worst of the two edges |
| Settled within 5 %, nominal | 0.52 us | 0.26 us |
| Worst overshoot, small / nominal / large parasitics | 12.5 / 26.6 / 28.0 V | 7.3 / 13.5 / 19.3 V |
| Loss at 48 V, 20 kHz | none | 148 mW (C V^2 f = 101 mW); about 170 mW at 51 V; double for unipolar |

- Parts: 68 Ohm 0.5 W 1206 (Yageo RC1206FR-7W68RL, LCSC C137210); 2.2 nF 100 V C0G 1206 (KEMET C1206C222J1GACTU, LCSC C2170897) or 200 V (KEMET C1206X222J2GEC7210, LCSC C2297336). LCSC numbers from a web search, stock not checked.
- Place: at the coil terminals. The same parts on the PCB footprints change the overshoot at the coil by less than 1 V and burn 122 mW (one footprint) to 221 mW (all three).
- Recommendation: back to "footprints unfitted, fit only if a scope shows ringing". If needed: 68 Ohm + 2.2 nF across the coil terminals.
- Bench trim: measure the ring frequency f1; add a known C until the frequency halves (parasitic C = added C / 3); R = 1 / (2 pi f1 C); snubber C = 3 to 4 times the parasitic C.
- Earlier values kept for the record: 97 V peak and "68 Ohm + 1.5 nF recommended at every coil" (first run, lossless model).
- Figure: fig12_Z_ringing_audit_damping_and_snubber_48V.png. Numbers: results_ringing_audit_PCB_V2.0.json.

## Snubber on the PCB footprints, and damping ratio (added 3 December 2026, deck sim_F4)

Where the snubber goes: across the coil terminals at the cage end of the cable (on the terminals or a small tag board at the coil), not on the driver board. The ringing is between the lead inductance and the winding capacitance at the coil; the board is on the driver side of that inductance.

Sweep on the board footprints only: R = 10 / 33 / 68 / 150 Ohm, C = 470 pF / 2.2 nF / 10 nF / 47 nF, footprint across the output only or all three footprints, small / nominal / large parasitics (120 runs). Worst overshoot at the coil terminals (small / nominal / large), loss per axis with nominal parasitics:

| Fitted on the board | Across the output only | Loss | All three footprints | Loss |
|---|---|---|---|---|
| Nothing | 12.5 / 26.6 / 28.0 V | none | | |
| 33 Ohm + 470 pF (value drawn on the board) | 11.9 / 26.4 / 28.0 V | 0.01 W | 11.4 / 26.2 / 27.9 V | 0.02 W |
| 68 Ohm + 2.2 nF | 11.4 / 26.2 / 27.9 V | 0.12 W | 10.3 / 25.8 / 27.8 V | 0.22 W |
| 10 Ohm + 2.2 nF | 9.8 / 25.5 / 27.8 V | 0.05 W | 6.4 / 23.6 / 27.3 V | 0.08 W |
| 33 Ohm + 10 nF | 9.9 / 25.6 / 27.7 V | 0.60 W | 6.5 / 23.9 / 27.2 V | 1.04 W |
| 10 Ohm + 10 nF | 3.4 / 20.3 / 26.0 V | 0.46 W | 3.1 / 5.9 / 20.8 V | 0.66 W |
| 10 Ohm + 47 nF | 2.2 / 6.3 / 21.0 V | 2.82 W | 2.9 / 9.4 / 18.7 V | 4.53 W |
| For comparison: 68 Ohm + 2.2 nF at the coil | 7.3 / 13.5 / 19.3 V | 0.15 W | | |

- With 33 Ohm or more nothing on the board helps (at most 3.7 V less, nominal). Only 10 Ohm with 10 nF or more has an effect; it loads the driver edge rather than damping the loop (4.8 A pulse per edge, 0.5 to 4.5 W per axis) and still leaves about 20 V with large parasitics. Not recommended. The board footprints stay unfitted.
- Damping ratio from the log decrement of the simulated ringing: first model 0.002 or less (Q 220 to over 1000); low damping 0.05 (Q 9.2); nominal 0.16 (Q 3.1); high about 0.5 or more (no second peak); small parasitics 0.13; large 0.20; with 68 Ohm + 2.2 nF at the coil about 0.5 or more (nominal), 0.44 (large). The hand value R / (2 sqrt(L/C)) = 31 / 126 = 0.24 is too high, because the 30 Ohm is in series with the 400 pF winding capacitance only.
- Bench: zeta = d / sqrt(4 pi^2 + d^2) with d = ln(A1 / A2) of two successive peaks on the same side.
- Figure: fig13_Z_snubber_on_PCB_footprints_sweep_48V.png. Numbers: results_pcb_snubber_sweep_and_damping_PCB_V2.0.json. Scripts: mk_pcb_snub_sweep.py, pcb_snub_res.py, pcb_snub_fig.py, ring_damping.py.
## VM damper, driver pin limits and order check (added 3 December 2026, deck sim_G)

VM damper R304 + C306 (3.3 Ohm + 10 nF, same on Y and Z), Z axis 3.27 A steps, 110 ns edges:

| Case | Swing of VM at the pins at an edge | Within 50 mV after | Loss in R |
|---|---|---|---|
| no damper | 0.88 V | 0.56 us | 0 |
| 3.3 Ohm + 10 nF (as fitted) | 0.89 V | 0.36 us | 0.2 mW |
| 1 Ohm + 100 nF | 0.62 V | 0.19 us | 0.9 mW |

Verdict: harmless, small benefit, keep as fitted. Not asked for by the DRV8262 datasheet.

Driver OUT pins in the ten sim_F1 cases: lowest -0.77 V, highest 0.09 V below VM, 0 ns beyond +/-1 V
(limit -1 V to VM + 1 V continuous). Generic body-diode model, no package or track inductance.

Board checks on 3 December: ERC 0 / 0; DRC 0 errors, 0 unconnected, parity 0, 209 silkscreen and library warnings.
Snubber footprint values changed from 33 Ohm + 470 pF to 68 Ohm + 2.2 nF (1206, not fitted).
Production files in jlcpcb/ regenerated from the V2.0 board. See section 7 of the report for the order check.

Scripts: scripts/vm_damper_res.py, scripts/driver_pin_limits.py. Results: results_VM_damper_PCB_V2.0.json,
results_driver_pin_limits_PCB_V2.0.json. Figure: fig14_VM_damper_48V.png.

## Numbers that differ between sources

| Item | Values found | Used |
|---|---|---|
| Pair inductance X / Y / Z | 17.5 / 18.8 / 20.1 mH (design document Table 8); 18.9 / 20.3 / 21.6 mH recalculated with mutual coupling; 21.0 mH for Z in the 30 V and 34 V runs | 18.9 / 20.3 / 21.6 mH |
| Z coil resistance | 8 Ohm (30 V and 34 V reports); 10.33 Ohm cold, 11.1 Ohm warm (design document, table prints 11.14) | 11.1 Ohm warm |
| Design current | 3.12 A (schematic notes, earlier reports); 2.47 / 2.46 / 3.27 A for 100 uT net | 2.47 / 2.46 / 3.27 A |
| Field at the design current | 100 uT net (design document); 120 / 113 / 138 uT produced by the pair (coil constant 48.57 / 45.75 / 42.09 uT/A, checked from the geometry, times 2.47 / 2.46 / 3.27 A). Same operating point: 100 uT net plus ambient cancellation and the 10 % margin | both, named as net and coil field |
| Coil voltage at the 100 uT current | 22.7 / 24.0 / 33.8 V cold (9.20 / 9.76 / 10.33 Ohm), 24.5 / 25.9 / 36.4 V warm; bridge voltage needed 26.0 / 27.5 / 38.5 V on V2.0 (Z needed 39.9 V on V1.0); "8 Ohm" in the project notes is the earlier coil design | warm values |
| Rail rise on stop, 100 uT | 51.3 V by hand (design-document L, no losses); 51.6 V by hand (recalculated L); 50.6 V simulated | 50.6 V |
| Damping ratio of the ringing (nominal) | 0.24 by hand; 0.16 from the simulated decay | 0.16 |
| Driver thermistor shutdown | 120 C (schematic); 100 C (30 V report, Appendix A4) | 120 C |

## Files

- Decks: `sim_A_reversal_*`, `sim_B_reversal_48V_100kHz`, `sim_C_snubber_*`, `sim_D_steady_*` (17 .asc), `sim_E_stop_rail_rise_48V.net`, with their .log files. The .raw files are not kept (about 2 GB).
- Figures here: fig1 (reversal, comparison model), fig2 (steady state), fig3 (ringing, comparison model), fig4 (junction against frequency), fig7 (reversal X Y Z), fig8 (ripple X Y Z), fig9 (junction X Y Z), fig10 (Z ringing), fig11 (stop rail rise).
- The sim A and B logs show "Current not found" for the .meas lines: the numbers for those runs were taken from the waveform files instead.
