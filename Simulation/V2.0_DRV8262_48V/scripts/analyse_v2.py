import sys, os, json
sys.path.insert(0, r"pylib")
import numpy as np
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from PyLTSpice import RawRead

RUN = sys.argv[1]
OUT = sys.argv[2]
os.makedirs(OUT, exist_ok=True)
plt.rcParams.update({"savefig.dpi": 200, "font.size": 9, "axes.grid": True, "grid.alpha": 0.3,
                     "axes.spines.top": False, "axes.spines.right": False})
AX = {"X": dict(R=9.92, L=18.9e-3, I=2.47, k=48.57), "Y": dict(R=10.53, L=20.3e-3, I=2.46, k=45.75),
      "Z": dict(R=11.1, L=21.6e-3, I=3.27, k=42.09)}
COL = {"X": "#1f5fa8", "Y": "#2e8b57", "Z": "#d1495b"}
C = ["#1f5fa8", "#d1495b", "#2e8b57", "#8c6bb1", "#e08e0b", "#555555"]
V, f, tc, Ron, Rsh, Rl, Dmax = 48.0, 20e3, 0.5e-6, 0.025 * 1.5, 0.010, 0.001, 1 - 2e-6 * 20e3
RTH, PQ, TAMB = 22.2, 0.41, 30.0
MODE = {0: "one side held", 1: "unipolar"}
PW = ["I(Lcoil)", "V(A)", "V(B)", "V(VBUS)", "I(Lsup)", "Id(M1)", "Id(M2)", "Id(M3)", "Id(M4)"]

def tax(r, s): return np.abs(np.asarray(r.get_axis(s), float))
def w(r, n, s): return np.asarray(r.get_trace(n).get_wave(s), float)
def avg(t, y, t0, t1):
    m = (t >= t0) & (t <= t1); return float(np.trapezoid(y[m], t[m]) / (t[m][-1] - t[m][0]))
def raw(name, traces): return RawRead(os.path.join(RUN, name + ".raw"), traces_to_read=traces)

def steady(name, k=None, R=None):
    rr = raw(name, PW); out = {}
    for s in rr.get_steps():
        t = tax(rr, s); t0, t1 = t[-1] - 0.5e-3, t[-1]; m = t >= t0
        i = w(rr, "I(Lcoil)", s); va, vb, vbus = w(rr, "V(A)", s), w(rr, "V(B)", s), w(rr, "V(VBUS)", s)
        pd = (vbus - va) * w(rr, "Id(M1)", s) + va * w(rr, "Id(M2)", s) + (vbus - vb) * w(rr, "Id(M3)", s) + vb * w(rr, "Id(M4)", s)
        e = {"I_A": avg(t, i, t0, t1), "ripple_mA": float(np.ptp(i[m]) * 1e3), "Pdrv_W": avg(t, pd, t0, t1),
             "Isup_A": avg(t, w(rr, "I(Lsup)", s), t0, t1), "Vbus_pp_V": float(np.ptp(vbus[m])),
             "VA_max_V": float(va[m].max()), "VA_min_V": float(va[m].min()), "VB_max_V": float(vb[m].max()), "VB_min_V": float(vb[m].min())}
        e["Tj_C"] = TAMB + RTH * (e["Pdrv_W"] + PQ)
        if k: e["B_uT"] = e["I_A"] * k; e["ripple_uT"] = e["ripple_mA"] / 1e3 * k
        if R: e["Pcoil_W"] = e["I_A"] ** 2 * R
        out[s] = e
    return out, rr

def reversal(name, target):
    rr = raw(name, ["I(Lcoil)"]); out = {}
    for s in rr.get_steps():
        t = tax(rr, s); i = w(rr, "I(Lcoil)", s)
        fin = avg(t, i, t[-1] - 0.5e-3, t[-1])
        k90 = np.where((t > 2e-3) & (i >= 0.9 * target))[0]
        k0 = np.where((t > 2e-3) & (i >= 0))[0]
        out[s] = {"final_A": fin, "t0_ms": float((t[k0[0]] - 2e-3) * 1e3) if len(k0) else None,
                  "t90_ms": float((t[k90[0]] - 2e-3) * 1e3) if len(k90) else None}
    return out, rr

def ringing(name, title, png):
    rc = raw(name, ["V(X)", "V(Z)", "V(A)", "V(B)", "V(VBUS)", "I(RsE)", "I(RsD)", "I(RcmP)", "I(RcmN)"])
    CFG = {0: "no snubber", 1: "PCB snubber 33R + 470pF at the connector", 2: "coil snubber 68R + 1.5nF at the coil"}
    ring = {}
    fig, axs = plt.subplots(1, 2, figsize=(11, 4.2))
    for s in rc.get_steps():
        t = tax(rc, s); v = w(rc, "V(X)", s) - w(rc, "V(Z)", s); va = w(rc, "V(A)", s); vbus = w(rc, "V(VBUS)", s)
        hi = va > 0.5 * vbus.mean(); out = {}
        for k2, (edges, nm) in enumerate(((np.where(~hi[:-1] & hi[1:])[0], "rising"), (np.where(hi[:-1] & ~hi[1:])[0], "falling"))):
            te = t[edges[-2]]
            mm = (t >= te - 0.5e-6) & (t <= te + 6e-6)
            axs[k2].plot((t[mm] - te) * 1e6, v[mm], lw=1.1, color=C[s], label=CFG[s])
            win = (t >= te) & (t <= te + 5e-6)
            low = (t >= te + 6e-6) & (t <= te + 8e-6)
            st = float(np.median(v[low])); seg = v[win] - st; ts = t[win]
            zc = ts[np.where(np.sign(seg[:-1]) != np.sign(seg[1:]))[0]]; zc = zc[zc > te + 20e-9]
            fr = float(1 / (2 * np.mean(np.diff(zc[:8]))) / 1e6) if len(zc) >= 3 else None
            pk = float(v[win].max()) if nm == "rising" else float(v[win].min())
            # amplitude left 2 us after the edge
            late = (t >= te + 2e-6) & (t <= te + 3e-6)
            out[nm] = {"peak_V": pk, "settled_V": st, "dev_V": abs(pk - st), "ring_MHz": fr, "pp_after_2us_V": float(np.ptp(v[late]))}
        m1 = t >= t[-1] - 0.5e-3
        out["P_coil_snubber_mW"] = float(np.mean(w(rc, "I(RsE)", s)[m1] ** 2) * 68 * 1e3)
        out["P_pcb_snubber_mW"] = float((np.mean(w(rc, "I(RsD)", s)[m1] ** 2) + np.mean(w(rc, "I(RcmP)", s)[m1] ** 2) + np.mean(w(rc, "I(RcmN)", s)[m1] ** 2)) * 33 * 1e3)
        out["Vcoil_max_V"] = float(v[m1].max()); out["Vcoil_min_V"] = float(v[m1].min())
        out["VA_max_V"] = float(va[m1].max()); out["VA_min_V"] = float(va[m1].min())
        ring[CFG[s]] = out
    for a2, nm in zip(axs, ("rising edge", "falling edge")):
        a2.set_title("Coil voltage V(X,Z), " + nm, fontsize=9); a2.set_xlabel("time from edge (us)"); a2.set_ylabel("V")
    axs[0].legend(fontsize=8, frameon=False, loc="lower right")
    fig.suptitle(title, fontsize=10); fig.tight_layout(); fig.savefig(os.path.join(OUT, png)); plt.close(fig)
    return ring

res = {"model": {"V": V, "fsw": f, "Rds_25C_mohm": 25, "Rds_hot_mohm": Ron * 1e3, "dead_time_ns": 300, "RthJA": RTH, "Pq_W": PQ, "Tamb_C": TAMB, "duty_limit": Dmax}}

# ---------- primary report model: 8 ohm, 20.1 mH, 3.12 A ----------
A, rA = reversal("sim_A_reversal_48V_20kHz", 3.12)
B, rB = reversal("sim_B_reversal_48V_100kHz", 3.12)
res["A_8ohm_20kHz"] = A; res["B_8ohm_100kHz"] = B
fig, ax = plt.subplots(figsize=(9, 4.6))
for s in rA.get_steps():
    t = tax(rA, s); i = w(rA, "I(Lcoil)", s); k = max(1, len(t) // 20000)
    ax.plot(t[::k] * 1e3, i[::k], color=C[s], lw=1.4, label="48 V, 20 kHz, " + MODE[s])
t = tax(rB, 0); i = w(rB, "I(Lcoil)", 0); k = max(1, len(t) // 20000)
ax.plot(t[::k] * 1e3, i[::k], color="#555555", lw=1.0, ls="--", label="48 V, 100 kHz, one side held")
old = r"..\\ltrun_34V\\sim_A_reversal_10k_34V_20kHz.raw"
if os.path.exists(old):
    ro = RawRead(old, traces_to_read=["I(Lcoil)"]); t = tax(ro, 0); i = w(ro, "I(Lcoil)", 0); k = max(1, len(t) // 20000)
    ax.plot(t[::k] * 1e3, i[::k], color="#999999", lw=1.0, ls=":", label="PCB V1.0: 34 V, 20 kHz, DRV8873S, one side held")
    res["old_34V_reversal_plotted"] = True
ax.axhline(3.12, color="k", lw=0.6); ax.axhline(-3.12, color="k", lw=0.6); ax.text(0.3, 3.25, "+3.12 A target", fontsize=8)
ax.set_xlabel("time (ms)"); ax.set_ylabel("Z coil current (A)")
ax.set_title("Z coil current reversal, -3.12 A to +3.12 A (8 ohm, 21.0 mH comparison model), DRV8262 at 48 V")
ax.legend(fontsize=8, loc="lower right", frameon=False)
fig.tight_layout(); fig.savefig(os.path.join(OUT, "fig1_Z_coil_current_reversal_48V_20kHz.png")); plt.close(fig)

D, rD = steady("sim_D_steady_48V_20kHz", R=8.0)
res["D_8ohm_20kHz"] = D
fig, axs = plt.subplots(3, 1, figsize=(9, 7.5), sharex=True)
for s in rD.get_steps():
    t = tax(rD, s); t0 = t[-1] - 0.2e-3; m = t >= t0; tt = (t[m] - t0) * 1e6
    axs[0].plot(tt, w(rD, "I(Lcoil)", s)[m], color=C[s], lw=1.2, label=MODE[s])
    axs[1].plot(tt, (w(rD, "V(A)", s) - w(rD, "V(B)", s))[m], color=C[s], lw=1.0)
    axs[2].plot(tt, w(rD, "I(Lsup)", s)[m], color=C[s], lw=1.0)
axs[0].set_ylabel("Z coil current (A)"); axs[1].set_ylabel("V(A) - V(B) (V)"); axs[2].set_ylabel("supply current (A)")
axs[2].set_xlabel("time (us), last 200 us of the run (four 50 us PWM periods)")
axs[0].set_title("Steady 3.12 A, 48 V, 20 kHz, DRV8262: coil current, bridge output and supply current")
axs[0].legend(fontsize=8, frameon=False)
fig.tight_layout(); fig.savefig(os.path.join(OUT, "fig2_steady_state_current_voltage_supply_48V_20kHz.png")); plt.close(fig)

res["C_8ohm_ringing"] = ringing("sim_C_snubber_48V_20kHz", "Ringing at the coil terminals, 48 V, 20 kHz, steady 3.12 A (8 ohm model), DRV8262 edges 110 ns",
                                "fig3_coil_voltage_edges_ringing_48V_20kHz.png")

FS, rF = steady("sim_D_steady_48V_fsweep", R=8.0)
names = ["10k_held", "10k_unipolar", "20k_held", "20k_unipolar", "100k_held", "100k_unipolar"]
res["fsweep_8ohm"] = {names[s]: FS[s] for s in FS}
fig, ax = plt.subplots(figsize=(9, 4.6))
xo = np.arange(3); wd = 0.2
oldv = {"held": [112, 129, 208], "unipolar": [129, 165, 264]}
newv = {"held": [FS[0]["Tj_C"], FS[2]["Tj_C"], FS[4]["Tj_C"]], "unipolar": [FS[1]["Tj_C"], FS[3]["Tj_C"], FS[5]["Tj_C"]]}
for j, (lab, vals, col, hatch) in enumerate((("V1.0 DRV8873S, one side held", oldv["held"], "#9db7d5", None), ("V1.0 DRV8873S, unipolar", oldv["unipolar"], "#e3a3ac", None),
                                             ("V2.0 DRV8262 48 V, one side held", newv["held"], "#1f5fa8", None), ("V2.0 DRV8262 48 V, unipolar", newv["unipolar"], "#d1495b", None))):
    b = ax.bar(xo + (j - 1.5) * wd, vals, wd, color=col, label=lab); ax.bar_label(b, fmt="%.0f", fontsize=7)
ax.axhline(150, color="#d1495b", lw=1, ls="--"); ax.text(2.6, 153, "150 C rating", fontsize=8, ha="right", color="#d1495b")
ax.set_xticks(xo); ax.set_xticklabels(["10 kHz\n(V1.0 at 34 V)", "20 kHz\n(V1.0 at 34 V)", "100 kHz\n(V1.0 at 30 V)"])
ax.set_ylabel("estimated driver junction (C)"); ax.legend(fontsize=7, frameon=False, loc="upper left")
ax.set_title("Driver junction estimate at steady 3.12 A, Tamb 30 C (V1.0: RthJA 27.8 C/W, V2.0: 22.2 C/W)")
fig.tight_layout(); fig.savefig(os.path.join(OUT, "fig4_driver_junction_temperature_vs_frequency.png")); plt.close(fig)

IL, _ = steady("sim_D_steady_48V_20kHz_Ilimit_6A49"); res["Ilimit_6A49_2ohm_load"] = IL
Z51, _ = steady("sim_D_steady_51V_20kHz_Z_100uT", k=AX["Z"]["k"], R=AX["Z"]["R"]); res["Z_100uT_51V"] = Z51

# ---------- Rev B coils, hot, at the 100 uT currents and at maximum ----------
raws = {}
for ax_, a in AX.items():
    Rtot = a["R"] + 2 * Ron + Rsh + 2 * Rl
    r = {"Rtot": Rtot, "tau_ms": a["L"] / Rtot * 1e3, "V_coil_at_I": a["I"] * a["R"], "duty_single_needed": a["I"] * Rtot / V + tc * f,
         "duty_limit": Dmax, "V_needed_single": a["I"] * Rtot / (Dmax - tc * f), "I_max_calc_A": (Dmax - tc * f) * V / Rtot}
    for tag in ("100uT", "Imax"):
        d, rr = steady("sim_D_steady_48V_20kHz_%s_%s" % (ax_, tag), k=a["k"], R=a["R"])
        for s in d: r["%s_%s" % (tag, MODE[s])] = d[s]
        if tag == "100uT": raws[ax_] = rr
    rv, rr = reversal("sim_A_reversal_48V_20kHz_%s_100uT" % ax_, a["I"])
    for s in rv: r["rev_" + MODE[s]] = rv[s]
    raws[ax_ + "_rev"] = rr
    res[ax_] = r
res["Z_ringing_100uT"] = ringing("sim_C_snubber_48V_20kHz_Z_100uT", "Ringing at the Z coil terminals, 48 V, 20 kHz, hot Rev B coil (11.1 ohm) at 3.27 A, DRV8262",
                                 "fig10_100uT_Z_ringing_48V_20kHz.png")

fig, ax1 = plt.subplots(figsize=(9, 4.6))
for axn, a in AX.items():
    rr = raws[axn + "_rev"]; t = tax(rr, 0); i = w(rr, "I(Lcoil)", 0); k = max(1, len(t) // 20000)
    ax1.plot(t[::k] * 1e3, i[::k] * a["k"], color=COL[axn], lw=1.4, label="%s axis, command %.2f A (%.0f uT)" % (axn, a["I"], a["I"] * a["k"]))
    ax1.axhline(a["I"] * a["k"], color=COL[axn], lw=0.6, ls=":")
ax1.axhline(100, color="k", lw=0.8, ls="--"); ax1.text(0.3, 103, "100 uT", fontsize=8)
ax1.set_xlabel("time (ms)"); ax1.set_ylabel("field from the coil pair (uT) = k x I")
ax1.set_title("Field reversal at 48 V, 20 kHz, one side held, hot Rev B coils, DRV8262 (dotted: commanded)")
ax1.legend(fontsize=8, frameon=False, loc="lower right")
fig.tight_layout(); fig.savefig(os.path.join(OUT, "fig7_100uT_reversal_XYZ_48V_20kHz.png")); plt.close(fig)

fig, axs = plt.subplots(1, 3, figsize=(11, 3.4), sharey=True)
for axp, (axn, a) in zip(axs, AX.items()):
    rr = raws[axn]
    for s, ls in ((0, "-"), (1, "--")):
        t = tax(rr, s); t0 = t[-1] - 150e-6; m = t >= t0; i = w(rr, "I(Lcoil)", s)[m]
        axp.plot((t[m] - t0) * 1e6, (i - i.mean()) * 1e3, color=COL[axn], ls=ls, lw=1.2, label=MODE[s])
    axp.set_title("%s axis, %.2f A command" % (axn, a["I"]), fontsize=9); axp.set_xlabel("time (us)")
    axp.legend(fontsize=7, frameon=False, loc="lower right")
axs[0].set_ylabel("coil current minus mean (mA)")
fig.suptitle("Ripple at 48 V and 20 kHz, hot Rev B coils, DRV8262", fontsize=10)
fig.tight_layout(); fig.savefig(os.path.join(OUT, "fig8_100uT_ripple_XYZ_48V_20kHz.png")); plt.close(fig)

fig, axb = plt.subplots(figsize=(9, 4.4))
xs = np.arange(3); wd = 0.2
for j, (key, lab, col) in enumerate((("100uT_one side held", "100 uT current, one side held", "#1f5fa8"), ("100uT_unipolar", "100 uT current, unipolar", "#d1495b"),
                                     ("Imax_one side held", "maximum current (96 % duty), one side held", "#8fb3dd"), ("Imax_unipolar", "maximum current, unipolar", "#eaa5ae"))):
    vals = [res[a][key]["Tj_C"] for a in AX]
    b = axb.bar(xs + (j - 1.5) * wd, vals, wd, color=col, label=lab); axb.bar_label(b, fmt="%.0f", fontsize=7)
axb.axhline(150, color="#d1495b", lw=1, ls="--"); axb.text(2.6, 152, "150 C rating", fontsize=8, ha="right", color="#d1495b")
axb.set_ylim(0, 165)
axb.set_xticks(xs); axb.set_xticklabels(["X (%.2f A, max %.2f A)" % (AX["X"]["I"], res["X"]["Imax_one side held"]["I_A"]), "Y (%.2f A, max %.2f A)" % (AX["Y"]["I"], res["Y"]["Imax_one side held"]["I_A"]),
                                         "Z (%.2f A, max %.2f A)" % (AX["Z"]["I"], res["Z"]["Imax_one side held"]["I_A"])])
axb.set_ylabel("estimated DRV8262 junction (C)"); axb.legend(fontsize=7, frameon=False, loc="upper left", ncol=2)
axb.set_title("Junction estimate per axis, 48 V, 20 kHz (Tamb 30 C, RthJA 22.2 C/W, no fan credit)")
fig.tight_layout(); fig.savefig(os.path.join(OUT, "fig9_100uT_junction_XYZ_48V.png")); plt.close(fig)

# ---------- stop: rail rise ----------
rE = raw("sim_E_stop_rail_rise_48V", ["V(vbus)", "I(Lx)", "I(Ly)", "I(Lz)", "I(Rtvs)"])
LAB = {0: "Z alone, 3.27 A, 48 V", 1: "X+Y+Z at the 100 uT currents, 48 V", 2: "X+Y+Z at the 100 uT currents, 51 V",
       3: "X+Y+Z at maximum current (cold coils), 48 V", 4: "X+Y+Z at maximum current, 51 V", 5: "as above, TVS at minimum breakdown 56.7 V", 6: "fault: Z at the 6.49 A limit into 2 ohm, 48 V", 7: "upper bound: X+Y+Z at 6.49 A into 2 ohm, 51 V"}
E = {}
fig, axs = plt.subplots(1, 2, figsize=(11, 4.2))
for s in rE.get_steps():
    t = tax(rE, s); v = w(rE, "V(vbus)", s)
    v0 = [48, 48, 51, 48, 51, 51, 48, 51][s]; iz = w(rE, "I(Lz)", s); late = t > 20e-6; v = v[late]; t = t[late]; iz = iz[late]; itv = w(rE, "I(Rtvs)", s)[late]
    E[LAB[s]] = {"Vbus_start_V": v0, "Vbus_max_V": float(v.max()), "rise_V": float(v.max() - v0), "Itvs_max_A": float(itv.max()), "E_tvs_J": float(np.trapezoid(v * itv, t)),
                 "t_Z_current_zero_ms": float(t[np.argmax(iz < 0.01)] * 1e3)}
    if s != 5: axs[0].plot(t * 1e3, v, color=(C + ["#000000", "#b8860b"])[s], lw=1.3, ls="--" if s >= 6 else "-", label=LAB[s])
for nm, col in (("I(Lx)", COL["X"]), ("I(Ly)", COL["Y"]), ("I(Lz)", COL["Z"])):
    axs[1].plot(tax(rE, 1) * 1e3, w(rE, nm, 1), color=col, lw=1.3, label=nm[2:4].upper()[1] + " coil")
for yv, lab in ((51, "TVS stand-off 51 V"), (56.7, "TVS breakdown, minimum 56.7 V"), (60, "DRV8262 operating maximum 60 V")):
    axs[0].axhline(yv, color="k", lw=0.6, ls=":"); axs[0].text(5.0 if yv > 52 else 2.4, yv + 0.15, lab, fontsize=7, ha="right")
axs[0].set_xlim(0, 5); axs[1].set_xlim(0, 2); axs[0].set_ylim(47, 64)
axs[0].set_xlabel("time after the stop opens (ms)"); axs[0].set_ylabel("48 V rail (V)"); axs[0].legend(fontsize=6, frameon=False, loc="lower right")
axs[1].set_xlabel("time after the stop opens (ms)"); axs[1].set_ylabel("coil current (A)"); axs[1].legend(fontsize=8, frameon=False)
axs[0].set_title("Rail rise, bridges Hi-Z, supply cannot sink, 4 x 330 uF", fontsize=9); axs[1].set_title("Coil currents coasting through the body diodes (100 uT case)", fontsize=9)
fig.tight_layout(); fig.savefig(os.path.join(OUT, "fig11_stop_rail_rise_48V.png")); plt.close(fig)
res["E_stop_rail_rise"] = E

json.dump(res, open(os.path.join(OUT, "results_PCB_V2.0_48V_20kHz.json"), "w"), indent=1)
def short(o):
    if isinstance(o, dict): return {k: short(v) for k, v in o.items()}
    if isinstance(o, float): return float("%.4g" % o)
    return o
print(json.dumps(short(res), indent=0))
