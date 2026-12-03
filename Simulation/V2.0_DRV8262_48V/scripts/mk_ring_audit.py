# Builds the ringing audit netlists (sim F) from the Z snubber deck netlist.
import sys, re, os
src, outdir = sys.argv[1], sys.argv[2]
t = open(src, encoding="latin-1").read()
lines = t.splitlines()
lines[0] = "* sim F: ringing audit, DRV8262 48 V, Z coil. Built from sim_C_snubber_48V_20kHz_Z_100uT by mk_ring_audit.py"
t = "\n".join(lines)
def sub(a, b, cnt=1):
    global t
    assert a in t, a
    t = t.replace(a, b)
sub("Llead1 CP X {Llead} Rser={Rlead}", "Llead1 CP X1 {Llead} Rser={Rlead}\nRlac1 X1 X {Rlac}\nLbp1 X1 X 10u")
sub("Llead2 Z B {Llead} Rser={Rlead}", "Llead2 Z Z1 {Llead} Rser={Rlead}\nRlac2 Z1 B {Rlac}\nLbp2 Z1 B 10u")
sub("Cw X Z {Cw}", "Cw X Z {Cw} Rser={Rw}")
t = re.sub(r"\.lib .*standard\.mos", ".lib standard.mos", t)
t = re.sub(r"\.step param cfg list 0 1 2\n", "", t)
t = re.sub(r"\.param tsave=14m tstop=15m dtmax=5n", ".param tsave=0.2m tstop=0.3m dtmax=2n", t)
t = re.sub(r"\.param kT=1.5 Tamb=30 SR=349e6", ".param kT=1.5 Tamb=30", t)
t = re.sub(r"\.param Llead=1u Rlead=1m Cw=400p Ccm=200p Lsup=0.5u Rsup=20m", ".param Rlead=1m Lsup=0.5u Rsup=20m", t)
t = re.sub(r"\.param RsD=33 CsD=.*\n", "", t)
t = re.sub(r"\.meas[^\n]*\n", "", t)
t = re.sub(r"\.save[^\n]*\n", ".save V(A) V(B) V(X) V(Z) V(CP) V(VBUS) I(RsE) I(RsD) I(RcmP) I(RcmN) I(Lcoil)\n", t)
head = t[:t.index(".backanno")]
NOTE = """* Added for the audit: Rw = loss in series with the winding capacitance (skin and proximity loss of the turns that carry the
* HF current). Rlac = AC resistance of each lead at the ringing frequency (in parallel with 10 uH so it is not there at DC).
* Both are estimates. Rw = 1m and Rlac = 1u reproduce the earlier lossless model.
"""
F1 = head + NOTE + """.step param case list 1 2 3 4 5 6 7 8 9 10
* case: 1 lossless (earlier model)  2 low damping  3 nominal damping  4 high damping  5 nominal, edge 220 ns  6 nominal, edge 55 ns
*       7 nominal, small parasitics  8 nominal, large parasitics  9 nominal, long lead + small C  10 nominal, short lead + large C
.param Rw=table(case,1,1m,2,10,3,30,4,100,5,30,6,30,7,30,8,30,9,30,10,30)
.param Rlac=table(case,1,1u,2,0.2,3,0.4,4,0.8,5,0.4,6,0.4,7,0.2,8,0.8,9,0.8,10,0.2)
.param SR=table(case,1,349e6,2,349e6,3,349e6,4,349e6,5,175e6,6,698e6,7,349e6,8,349e6,9,349e6,10,349e6)
.param Llead=table(case,1,1u,2,1u,3,1u,4,1u,5,1u,6,1u,7,0.5u,8,2u,9,2u,10,0.5u)
.param Cw=table(case,1,400p,2,400p,3,400p,4,400p,5,400p,6,400p,7,150p,8,1000p,9,150p,10,1000p)
.param Ccm=table(case,1,200p,2,200p,3,200p,4,200p,5,200p,6,200p,7,100p,8,400p,9,100p,10,400p)
.param RsD=33 CsD=1f RsCM=33 CsCM=1f RsE=68 CsE=1f
.backanno
.end
"""
F2 = head + NOTE + """* Snubber at the coil terminals: R and C swept, for three sets of parasitics, nominal damping.
.step param RsE list 33 47 56 68 82 100 150
.step param CsE list 1n 1.5n 2.2n 3.3n 4.7n
.step param pc list 1 2 3
.param Rw=30 SR=349e6
.param Rlac=table(pc,1,0.2,2,0.4,3,0.8)
.param Llead=table(pc,1,0.5u,2,1u,3,2u)
.param Cw=table(pc,1,150p,2,400p,3,1000p)
.param Ccm=table(pc,1,100p,2,200p,3,400p)
.param RsD=33 CsD=1f RsCM=33 CsCM=1f
.backanno
.end
"""
F3 = head + NOTE + """* Same snubber values fitted on the PCB footprints instead (across the output and each output to ground), nominal case.
.step param cfgp list 0 1 2
* cfgp 0: nothing fitted. 1: PCB differential footprint with 68R + 2.2n. 2: all three PCB footprints with 68R + 2.2n.
.param Rw=30 SR=349e6 Rlac=0.4 Llead=1u Cw=400p Ccm=200p
.param RsD=68 CsD={if(cfgp>=1,2.2n,1f)} RsCM=68 CsCM={if(cfgp==2,2.2n,1f)} RsE=68 CsE=1f
.backanno
.end
"""
for nm, tx in (("sim_F1_ringing_audit_damping_48V.net", F1), ("sim_F2_coil_snubber_sweep_48V.net", F2), ("sim_F3_pcb_snubber_check_48V.net", F3)):
    open(os.path.join(outdir, nm), "w", encoding="latin-1", newline="\n").write(tx)
    print("wrote", nm)
