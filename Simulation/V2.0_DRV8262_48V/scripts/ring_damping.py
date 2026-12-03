# Damping ratio of the coil-terminal ringing from the simulated decay (log decrement of successive half-cycle extrema).
import sys, os, json
sys.path.insert(0, sys.argv[2])
import numpy as np
from PyLTSpice import RawRead
D = sys.argv[1]
TR = ["V(A)", "V(X)", "V(Z)", "V(VBUS)"]
def zeta(r, s, edge="rise"):
    t = np.abs(np.asarray(r.get_axis(s), float)); g = lambda n: np.asarray(r.get_trace(n).get_wave(s), float)
    va, d = g("V(A)"), g("V(X)") - g("V(Z)"); V = g("V(VBUS)").mean(); hi = va > 0.5*V
    ed = np.where(~hi[:-1] & hi[1:])[0] if edge == "rise" else np.where(hi[:-1] & ~hi[1:])[0]
    te = t[ed[-1]] if t[ed[-1]] < t[-1] - 12e-6 else t[ed[-2]]
    w = (t >= te + 0.12e-6) & (t <= te + 10e-6)          # after the edge has finished
    st = np.median(d[(t > te + 8e-6) & (t < te + 10e-6)]); y = d[w] - st; tw = t[w] - te
    dy = np.diff(y); k = np.where(np.sign(dy[:-1]) != np.sign(dy[1:]))[0] + 1
    ext = [(tw[i], y[i]) for i in k if abs(y[i]) > 0.15]
    # keep alternating-sign extrema only
    e2 = []
    for a in ext:
        if not e2 or np.sign(a[1]) != np.sign(e2[-1][1]): e2.append(a)
        elif abs(a[1]) > abs(e2[-1][1]): e2[-1] = a
    if len(e2) < 2: return dict(zeta=None, n=len(e2))
    n = min(len(e2), 8)
    dl = np.log(abs(e2[0][1]) / abs(e2[n-1][1])) / (n - 1)       # per half cycle
    z = dl / np.sqrt(np.pi**2 + dl**2)
    Th = (e2[n-1][0] - e2[0][0]) / (n - 1)
    return dict(zeta=float(z), Q=float(1/(2*z)), f_MHz=float(0.5/Th/1e6), n=n, first=[float(e2[0][1]), float(e2[1][1])])
out = {}
r = RawRead(os.path.join(D, "sim_F1_ringing_audit_damping_48V.raw"), traces_to_read=TR)
for s, nm in ((0, "lossless"), (1, "low"), (2, "nominal"), (3, "high"), (6, "small"), (7, "large")):
    out[nm] = {e: zeta(r, s, e) for e in ("rise", "fall")}; print(nm, out[nm])
r = RawRead(os.path.join(D, "sim_F2_coil_snubber_sweep_48V.raw"), traces_to_read=TR)
Rl = [33, 47, 56, 68, 82, 100, 150]; Cl = [1, 1.5, 2.2, 3.3, 4.7]
for pc in (1, 2, 3):
    k = (pc - 1)*35 + Cl.index(2.2)*7 + Rl.index(68)
    out["snub_pc%d" % pc] = {e: zeta(r, k, e) for e in ("rise", "fall")}; print("snubber 68R 2.2n set", pc, out["snub_pc%d" % pc])
json.dump(out, open(os.path.join(D, "damping_results.json"), "w"), indent=1)