# Results and figure for sim G (VM node with and without the VM damper).
import sys, os, json
sys.path.insert(0, sys.argv[2])
import numpy as np
import matplotlib; matplotlib.use("Agg")
import matplotlib.pyplot as plt
from PyLTSpice import RawRead
r = RawRead(os.path.join(sys.argv[1], "sim_G_VM_damper_48V.raw"), traces_to_read=["V(vm)", "I(Rd)"])
lab = ["no damper", "3.3 Ω + 10 nF (as fitted)", "1 Ω + 100 nF"]; col = ["#7f8c8d", "#c0392b", "#1e8449"]; Rv = [1e9, 3.3, 1.0]
fig, ax = plt.subplots(1, 2, figsize=(11, 3.8), dpi=200); res = {}
MHZ = 1e6
for s in r.get_steps():
    t = np.abs(np.asarray(r.get_axis(s), float)); vm = np.asarray(r.get_trace("V(vm)").get_wave(s), float); cur = np.asarray(r.get_trace("I(Rd)").get_wave(s), float)
    o = {}
    for j, (nm, te) in enumerate((("on", 10e-6), ("off", 10e-6 + 38.51e-6))):
        w = (t > te - 0.1e-6) & (t < te + 2.0e-6); y = vm[w]; tw = t[w] - te
        st = np.median(vm[(t > te + 1.5e-6) & (t < te + 2e-6)]); d = y - st
        post = tw > 0.13e-6; dp = d[post]; tp = tw[post]
        zc = tp[np.where(np.sign(dp[:-1]) != np.sign(dp[1:]))[0]]
        f = (0.5 / np.mean(np.diff(zc[:6]))) / MHZ if len(zc) >= 4 else 0
        idx = np.where(np.abs(dp) > 0.05)[0]
        o[nm] = dict(vmin=float(y.min()), vmax=float(y.max()), ring_pp_after_edge=float(dp.max() - dp.min()), f_MHz=float(f), settle_50mV_us=float(tp[idx[-1]] * MHZ) if len(idx) else 0.0)
        ax[j].plot(tw * MHZ, y, color=col[s], lw=1.1, label=lab[s])
    m = t > 45e-6
    o["P_mW"] = float(np.trapezoid(cur[m]**2, t[m]) / (t[m][-1] - t[m][0]) * Rv[s] * 1e3); o["period_min"] = float(vm[m].min()); o["period_max"] = float(vm[m].max())
    res[lab[s]] = o; print(lab[s], json.dumps(o))
for a, ti in zip(ax, ("Bridge turns on (3.27 A drawn from VM)", "Bridge turns off")):
    a.set_title(ti, fontsize=10); a.set_xlabel("Time from the edge (µs)"); a.set_ylabel("Voltage at the VM pins (V)"); a.grid(alpha=0.3)
ax[0].legend(fontsize=8); fig.tight_layout(); fig.savefig(sys.argv[3]); json.dump(res, open(sys.argv[4], "w"), indent=1)
