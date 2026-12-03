import sys, os, json
sys.path.insert(0, r"")
import numpy as np
from PyLTSpice import RawRead
D = sys.argv[1]
def meas(r, s, Rs=None):
    t = np.abs(np.asarray(r.get_axis(s), float)); g = lambda n: np.asarray(r.get_trace(n).get_wave(s), float)
    va, vx, vz, vbus = g("V(A)"), g("V(X)"), g("V(Z)"), g("V(VBUS)")
    V = vbus.mean(); hi = va > 0.5*V; d = vx - vz; o = {}
    for nm, ed in (("rise", np.where(~hi[:-1] & hi[1:])[0]), ("fall", np.where(hi[:-1] & ~hi[1:])[0])):
        te = t[ed[-1]] if t[ed[-1]] < t[-1] - 12e-6 else t[ed[-2]]
        w = (t >= te - 0.3e-6) & (t <= te + 10e-6); st = np.median(d[(t > te + 8e-6) & (t < te + 10e-6)])
        y = d[w] - st; tw = t[w] - te
        a, b = (0.1*V, 0.9*V)
        mm = (t > te - 1e-6) & (t < te + 1e-6)
        tr = abs(t[mm][np.argmax(va[mm] > b)] - t[mm][np.argmax(va[mm] > a)]) if nm == "rise" else abs(t[mm][np.argmax(va[mm] < a)] - t[mm][np.argmax(va[mm] < b)])
        post = tw > 0.02e-6
        over = y[post].max() if nm == "rise" else -y[post].min()
        # settling: last time |y| > 5 % of V
        idx = np.where(np.abs(y) > 0.05*V)[0]; ts = tw[idx[-1]] if len(idx) else 0
        sg = y[post]; zc = tw[post][np.where(np.sign(sg[:-1]) != np.sign(sg[1:]))[0]]
        f = 1/(2*np.mean(np.diff(zc[:6]))) if len(zc) >= 4 else 0
        o[nm] = dict(peak=float(d[w].max() if nm == "rise" else d[w].min()), over=float(over), settle_us=float(ts*1e6), f_MHz=float(f/1e6), tr_ns=float(tr*1e9),
                     vx_max=float(vx[w].max()), vx_min=float(vx[w].min()), vz_max=float(vz[w].max()), vz_min=float(vz[w].min()))
    m1 = t >= t[-1] - 50e-6
    if Rs: o["P_mW"] = float(np.mean(g("I(RsE)")[m1]**2)*Rs*1e3)
    o["Ppcb"] = float((np.mean(g("I(RsD)")[m1]**2) + np.mean(g("I(RcmP)")[m1]**2) + np.mean(g("I(RcmN)")[m1]**2))*68*1e3)
    return o
TR = ["V(A)", "V(X)", "V(Z)", "V(VBUS)", "I(RsE)", "I(RsD)", "I(RcmP)", "I(RcmN)"]
res = {}
r = RawRead(os.path.join(D, "sim_F1_ringing_audit_damping_48V.raw"), traces_to_read=TR)
res["F1"] = {}
for s in r.get_steps():
    o = meas(r, s); res["F1"][s+1] = o
    print("F1 case %2d rise: peak %.1f over %.1f settle %.2fus f %.2f tr %.0f | fall: peak %.1f over %.1f settle %.2fus tr %.0f | Vx %.0f..%.0f" % (
        s+1, o["rise"]["peak"], o["rise"]["over"], o["rise"]["settle_us"], o["rise"]["f_MHz"], o["rise"]["tr_ns"], o["fall"]["peak"], o["fall"]["over"], o["fall"]["settle_us"], o["fall"]["tr_ns"],
        min(o["rise"]["vx_min"], o["fall"]["vx_min"]), max(o["rise"]["vx_max"], o["fall"]["vx_max"])))
r = RawRead(os.path.join(D, "sim_F3_pcb_snubber_check_48V.raw"), traces_to_read=TR)
res["F3"] = {}
for s in r.get_steps():
    o = meas(r, s); res["F3"][s] = o
    print("F3 cfgp %d rise over %.1f settle %.2f | fall over %.1f settle %.2f | Ppcb %.0f mW" % (s, o["rise"]["over"], o["rise"]["settle_us"], o["fall"]["over"], o["fall"]["settle_us"], o["Ppcb"]))
r = RawRead(os.path.join(D, "sim_F2_coil_snubber_sweep_48V.raw"), traces_to_read=TR)
Rl = [33, 47, 56, 68, 82, 100, 150]; Cl = [1, 1.5, 2.2, 3.3, 4.7]
res["F2"] = {}
steps = r.get_steps()
# LTspice nests: first .step is the innermost (fastest)
k = 0
for pc in (1, 2, 3):
    for C in Cl:
        for R in Rl:
            o = meas(r, steps[k], R); k += 1
            res["F2"]["%d_%g_%g" % (pc, R, C)] = o
print("\nF2: worst overshoot (V) of rise/fall, / settle us / P mW   rows C nF, cols R =", Rl)
for pc in (1, 2, 3):
    print("parasitic set", pc)
    for C in Cl:
        print("  C=%.1fn " % C + "  ".join("%4.1f/%.2f/%3.0f" % (max(res["F2"]["%d_%g_%g" % (pc, R, C)][e]["over"] for e in ("rise", "fall")),
              max(res["F2"]["%d_%g_%g" % (pc, R, C)][e]["settle_us"] for e in ("rise", "fall")), res["F2"]["%d_%g_%g" % (pc, R, C)]["P_mW"]) for R in Rl))
print("\nworst over all three sets")
for C in Cl:
    print("  C=%.1fn " % C + "  ".join("%4.1f/%.2f" % (max(res["F2"]["%d_%g_%g" % (pc, R, C)][e]["over"] for e in ("rise", "fall") for pc in (1, 2, 3)),
          max(res["F2"]["%d_%g_%g" % (pc, R, C)][e]["settle_us"] for e in ("rise", "fall") for pc in (1, 2, 3))) for R in Rl))
json.dump(res, open(os.path.join(D, "ring_audit_results.json"), "w"), indent=1)
