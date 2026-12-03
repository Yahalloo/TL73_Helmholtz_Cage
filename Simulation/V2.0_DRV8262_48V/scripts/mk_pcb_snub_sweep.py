# Builds sim F4 (snubber sweep on the PCB footprints) from the sim F3 netlist.
import sys, os
src, outdir = sys.argv[1], sys.argv[2]
t = open(src, encoding="latin-1").read()
head = t[:t.index("* Same snubber values")]
F4 = head + """* Snubber fitted on the PCB footprints only (nothing at the coil): R and C swept, three sets of parasitics, nominal damping.
* cfgp 1: differential footprint (across the output) only. 2: all three footprints (across the output and each output to ground).
.step param RsD list 10 33 68 150
.step param CsDv list 1f 470p 2.2n 10n 47n
.step param cfgp list 1 2
.step param pc list 1 2 3
.param Rw=30 SR=349e6
.param Rlac=table(pc,1,0.2,2,0.4,3,0.8)
.param Llead=table(pc,1,0.5u,2,1u,3,2u)
.param Cw=table(pc,1,150p,2,400p,3,1000p)
.param Ccm=table(pc,1,100p,2,200p,3,400p)
.param CsD={CsDv} RsCM={RsD} CsCM={if(cfgp==2,CsDv,1f)} RsE=68 CsE=1f
.backanno
.end
"""
open(os.path.join(outdir, "sim_F4_pcb_snubber_sweep_48V.net"), "w", encoding="latin-1", newline="\n").write(F4)
print("wrote")