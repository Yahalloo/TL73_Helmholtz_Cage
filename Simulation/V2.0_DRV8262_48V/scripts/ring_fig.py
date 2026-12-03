import sys, os
sys.path.insert(0, r"")
import numpy as np, matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from PyLTSpice import RawRead
D, OUT = sys.argv[1], sys.argv[2]
plt.rcParams.update({"savefig.dpi": 200, "font.size": 9, "axes.grid": True, "grid.alpha": 0.3, "axes.spines.top": False, "axes.spines.right": False})
TR = ["V(A)", "V(X)", "V(Z)", "V(VBUS)"]
r1 = RawRead(os.path.join(D, "sim_F1_ringing_audit_damping_48V.raw"), traces_to_read=TR)
r2 = RawRead(os.path.join(D, "sim_F2_coil_snubber_sweep_48V.raw"), traces_to_read=TR)
def seg(r, s, rising):
    t = np.abs(np.asarray(r.get_axis(s), float)); g = lambda n: np.asarray(r.get_trace(n).get_wave(s), float)
    va = g("V(A)"); d = g("V(X)") - g("V(Z)"); hi = va > 24
    ed = np.where(~hi[:-1] & hi[1:])[0] if rising else np.where(hi[:-1] & ~hi[1:])[0]
    te = t[ed[-1]] if t[ed[-1]] < t[-1] - 12e-6 else t[ed[-2]]
    m = (t >= te - 0.3e-6) & (t <= te + 3e-6); return (t[m] - te)*1e6, d[m]
fig, ax = plt.subplots(2, 2, figsize=(11, 7))
sets = [(r1, 0, "#bbbbbb", "earlier model: no high-frequency loss"), (r1, 1, "#e08e0b", "low damping (10 ohm, 0.2 ohm)"), (r1, 2, "#d1495b", "nominal damping (30 ohm, 0.4 ohm)"), (r1, 3, "#1f5fa8", "high damping (100 ohm, 0.8 ohm)")]
for k, rising in enumerate((True, False)):
    for r, s, c, lab in sets:
        x, y = seg(r, s, rising); ax[0][k].plot(x, y, color=c, lw=1.1, label=lab)
    ax[0][k].set_title("No snubber, %s edge" % ("rising" if rising else "falling"), fontsize=9)
    for r, s, c, lab in ((r1, 2, "#d1495b", "no snubber, nominal damping"), (r2, 52, "#2e8b57", "68 ohm + 2.2 nF at the coil terminals")):
        x, y = seg(r, s, rising); ax[1][k].plot(x, y, color=c, lw=1.1, label=lab)
    ax[1][k].set_title("With the coil snubber, %s edge" % ("rising" if rising else "falling"), fontsize=9)
    for a in (ax[0][k], ax[1][k]): a.set_xlabel("time from edge (us)"); a.set_ylabel("coil voltage V(X,Z) (V)")
ax[0][0].legend(fontsize=7.5, frameon=False, loc="lower right"); ax[1][0].legend(fontsize=7.5, frameon=False, loc="lower right")
fig.suptitle("Ringing at the Z coil terminals, 48 V, 20 kHz, 3.27 A: effect of high-frequency loss in the model, and of the snubber", fontsize=10)
fig.tight_layout(); fig.savefig(os.path.join(OUT, "fig12_Z_ringing_audit_damping_and_snubber_48V.png")); print("ok")
