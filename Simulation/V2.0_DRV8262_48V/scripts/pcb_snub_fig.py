# Figure 13: snubber on the PCB footprints against a snubber at the coil. Also merges the sim F4 and damping numbers into one JSON.
import sys, os, json
sys.path.insert(0, sys.argv[2])
import matplotlib; matplotlib.use("Agg")
import matplotlib.pyplot as plt
D, OUT = sys.argv[1], sys.argv[3]
P = json.load(open(os.path.join(D, "pcb_snub_sweep_results.json"))); Z = json.load(open(os.path.join(D, "damping_results.json")))
A = json.load(open(os.path.join(OUT, "results_ringing_audit_PCB_V2.0.json")))
coil = A["F2"]["2_68_2.2"]; coil_over = max(coil["rise"]["over"], coil["fall"]["over"]); coil_P = coil["P_mW"]
json.dump({"F4_pcb_footprint_sweep": P, "damping_from_log_decrement": Z,
           "note": "F4 keys: parasitic set (1 small, 2 nominal, 3 large) _ footprints (1 differential only, 2 all three) _ C _ R ohm. worst = larger overshoot of the two edges at the coil terminals, V; P_mW = loss in the PCB snubber resistors."},
          open(os.path.join(OUT, "results_pcb_snubber_sweep_and_damping_PCB_V2.0.json"), "w"), indent=1)
Rl = [10, 33, 68, 150]; Cl = ["470p", "2.2n", "10n", "47n"]; Cv = [0.47, 2.2, 10, 47]
col = {10: "#c0392b", 33: "#e08e0b", 68: "#2471a3", 150: "#7f8c8d"}
fig, ax = plt.subplots(1, 2, figsize=(11, 4.3), dpi=200)
none = P["2_1_none_68"]["worst"]
for R in Rl:
    for cf, ls in ((1, "-"), (2, "--")):
        ax[0].plot(Cv, [P["2_%d_%s_%d" % (cf, C, R)]["worst"] for C in Cl], ls, marker="o", ms=4, color=col[R], label=("%d Ω" % R) if cf == 1 else None)
        ax[1].plot(Cv, [P["2_%d_%s_%d" % (cf, C, R)]["P_mW"]/1000 for C in Cl], ls, marker="o", ms=4, color=col[R])
ax[0].axhline(none, color="k", lw=1); ax[0].text(0.5, none + 0.5, "no snubber: %.1f V" % none, fontsize=8)
ax[0].axhline(coil_over, color="#1e8449", lw=1.6); ax[0].text(0.5, coil_over + 0.5, "68 Ω + 2.2 nF at the coil terminals: %.1f V, %.0f mW" % (coil_over, coil_P), fontsize=8, color="#1e8449")
ax[1].axhline(0.5, color="k", lw=1, ls=":"); ax[1].text(0.5, 0.56, "0.5 W rating of a 1206 resistor", fontsize=8)
ax[1].plot([2.2], [coil_P/1000], "s", color="#1e8449", ms=7); ax[1].text(2.6, coil_P/1000*0.72, "at the coil", fontsize=8, color="#1e8449")
for a in ax: a.set_xscale("log"); a.set_xticks(Cv); a.set_xticklabels(["470 pF", "2.2 nF", "10 nF", "47 nF"]); a.grid(alpha=0.3); a.set_xlabel("Capacitor on the PCB footprint")
ax[0].set_ylim(0, 30); ax[0].set_ylabel("Worst overshoot at the coil terminals (V)"); ax[0].set_title("Overshoot at the coil, nominal cable and coil", fontsize=10)
ax[1].set_yscale("log"); ax[1].set_ylabel("Loss in the PCB snubber resistors (W)"); ax[1].set_title("Loss per axis at 48 V, 20 kHz", fontsize=10)
ax[0].legend(title="Resistor (solid: across the output;\ndashed: all three footprints)", fontsize=8, title_fontsize=8, loc="lower left")
fig.tight_layout(); fig.savefig(os.path.join(OUT, "fig13_Z_snubber_on_PCB_footprints_sweep_48V.png")); print("ok", coil_over, coil_P)