# Results of sim F4: snubber sweep on the PCB footprints. Overshoot at the coil terminals and loss in the PCB snubber resistors.
import sys, os, json
sys.path.insert(0, sys.argv[2])
import numpy as np
from PyLTSpice import RawRead
D = sys.argv[1]
TR = ["V(A)", "V(X)", "V(Z)", "V(VBUS)", "I(RsD)", "I(RcmP)", "I(RcmN)"]
Rl = [10, 33, 68, 150]; Cl = ["none", "470p", "2.2n", "10n", "47n"]
r = RawRead(os.path.join(D, "sim_F4_pcb_snubber_sweep_48V.raw"), traces_to_read=TR)
def meas(s, R):
    t = np.abs(np.asarray(r.get_axis(s), float)); g = lambda n: np.asarray(r.get_trace(n).get_wave(s), float)
    va, d = g("V(A)"), g("V(X)") - g("V(Z)"); V = g("V(VBUS)").mean(); hi = va > 0.5*V; o = {}
    for nm, ed in (("rise", np.where(~hi[:-1] & hi[1:])[0]), ("fall", np.where(hi[:-1] & ~hi[1:])[0])):
        te = t[ed[-1]] if t[ed[-1]] < t[-1] - 12e-6 else t[ed[-2]]
        w = (t >= te - 0.3e-6) & (t <= te + 10e-6); st = np.median(d[(t > te + 8e-6) & (t < te + 10e-6)])
        y = d[w] - st; tw = t[w] - te; post = tw > 0.02e-6
        idx = np.where(np.abs(y) > 0.05*V)[0]
        o[nm] = dict(over=float(y[post].max() if nm == "rise" else -y[post].min()), settle_us=float(tw[idx[-1]]*1e6) if len(idx) else 0.0)
    m1 = t >= t[-1] - 50e-6
    o["P_mW"] = float(sum(np.mean(g(n)[m1]**2) for n in ("I(RsD)", "I(RcmP)", "I(RcmN)"))*R*1e3)
    o["worst"] = max(o["rise"]["over"], o["fall"]["over"]); o["settle"] = max(o["rise"]["settle_us"], o["fall"]["settle_us"])
    return o
res = {}; steps = r.get_steps(); print("steps", len(steps))
for pc in (1, 2, 3):
    for cf in (1, 2):
        print("parasitic set %d, %s   worst overshoot V / settle us / loss mW   cols R =" % (pc, "differential footprint" if cf == 1 else "all three footprints"), Rl)
        for ci, C in enumerate(Cl):
            row = []
            for ri, R in enumerate(Rl):
                o = meas(steps[((pc-1)*2 + (cf-1))*20 + ci*4 + ri], R); res["%d_%d_%s_%d" % (pc, cf, C, R)] = o
                row.append("%5.1f/%.2f/%5.0f" % (o["worst"], o["settle"], o["P_mW"]))
            print("  C=%-5s " % C + "  ".join(row))
json.dump(res, open(os.path.join(D, "pcb_snub_sweep_results.json"), "w"), indent=1)