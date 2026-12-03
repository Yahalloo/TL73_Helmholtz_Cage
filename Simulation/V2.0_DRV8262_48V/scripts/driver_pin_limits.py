# Voltage at the driver output pins (nodes A and B) in the sim F1 cases, against VM and ground.
import sys, os, json
sys.path.insert(0, sys.argv[2])
import numpy as np
from PyLTSpice import RawRead
r = RawRead(os.path.join(sys.argv[1], "sim_F1_ringing_audit_damping_48V.raw"), traces_to_read=["V(A)", "V(B)", "V(VBUS)"])
names = ["lossless", "low damping", "nominal", "high damping", "edge 220 ns", "edge 55 ns", "small parasitics", "large parasitics", "long lead small C", "short lead large C"]
out = {}
for s in r.get_steps():
    t = np.abs(np.asarray(r.get_axis(s), float)); g = lambda n: np.asarray(r.get_trace(n).get_wave(s), float)
    a, b, vm = g("V(A)"), g("V(B)"), g("V(VBUS)")
    dt = np.gradient(t)
    o = {}
    for nm, v in (("A", a), ("B", b)):
        above = v - vm
        o[nm] = dict(max_above_VM=float(above.max()), min_below_GND=float(v.min()),
                     ns_above_VM_plus_1=float(dt[above > 1.0].sum() * 1e9), ns_below_minus_1=float(dt[v < -1.0].sum() * 1e9))
    o["VM_min"] = float(vm.min()); o["VM_max"] = float(vm.max()); out[names[s]] = o
    print("%-20s A: +%.2f V over VM, %.2f V min | B: +%.2f V over VM, %.2f V min | time beyond +/-1 V: %.0f ns | VM %.2f..%.2f" % (
        names[s], o["A"]["max_above_VM"], o["A"]["min_below_GND"], o["B"]["max_above_VM"], o["B"]["min_below_GND"],
        o["A"]["ns_above_VM_plus_1"] + o["A"]["ns_below_minus_1"] + o["B"]["ns_above_VM_plus_1"] + o["B"]["ns_below_minus_1"], o["VM_min"], o["VM_max"]))
json.dump(out, open(os.path.join(sys.argv[1], "pin_limits.json"), "w"), indent=1)
