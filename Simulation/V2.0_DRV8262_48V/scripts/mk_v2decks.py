# Makes the PCB V2.0 decks (DRV8262, 48 V) from the 34 V / 20 kHz DRV8873S decks. Old decks are not changed.
import os, re, shutil, sys
SIM = r"D:\GoogleDrive_Personal\Documents\Uni Courses\Final Year\T1\ELEC 491\Project_Design_Files\Repositry\PCB_V2.0\TL73_Helmholtz_Cage\Simulation"
OUT = os.path.join(SIM, "V2.0_DRV8262_48V")
RUN = sys.argv[1]
TC = sys.argv[2] if len(sys.argv) > 2 else "0.5u"
only = sys.argv[3].split(",") if len(sys.argv) > 3 else None
AX = {"X": (9.92, "18.9m", 2.47), "Y": (10.53, "20.3m", 2.46), "Z": (11.1, "21.6m", 3.27)}
def rd(base): return open(os.path.join(SIM, base + ".asc"), "rb").read().decode("latin-1")
def must(s, a, b, n=None):
    if a not in s: raise Exception("missing: " + a)
    return s.replace(a, b)
def common(s, vbus=48):
    s = re.sub(r"Vbus=34\b", "Vbus=%d" % vbus, s)
    s = must(s, ";34 V SUPPLY (as on the PCB)", ";%d V SUPPLY (PCB V2.0: 4 x 330 uF on the board, one per driver is modelled)" % vbus)
    s = must(s, "(DRV8873 output stage)", "(DRV8262 output stage, single H-bridge mode: both halves in parallel)")
    s = must(s, "the DRV8873 logic do", "the DRV8262 logic do")
    s = s.replace("DRV8873S, ", "DRV8262, %d V, " % vbus)
    s = must(s, "mode 0: EN (PWM) and PH (direction).  mode 1: PWM_A and PWM_B.",
             "mode 0: one of PWM_A / PWM_B held, the other one pulsed (slow decay).  mode 1: PWM_A and PWM_B both pulsed.")
    s = re.sub(r";---- DRV8873 values \([^\r\n]*", ";---- DRV8262 values, TI SLVSFV5C p. 8 to 10: single H-bridge 25 mOhm per FET at 25 C (43 / 40 mOhm at 150 C), RthJA 22.2 C/W (DDW), tRF 110 ns, dead time 300 ns, tPD 600 ns. Pq = 48 V x 8.5 mA ----", s)
    s = must(s, "Rds=75m td=300n Vg=5 Cgdx=0.1n RthJA=27.8 Pq=0.12 tmin=2u", "Rds=25m td=300n Vg=5 Cgdx=0.1n RthJA=22.2 Pq=0.41 tmin=2u")
    s = must(s, "SR=53.2e6", "SR=349e6")
    s = must(s, "tc={if(fsw>50k,1.1u,1.5u)}", "tc=%s" % TC)
    return s
SHORT = "!.save I(Lcoil) V(A) V(B) V(X) V(Z) V(VBUS) V(sig1) V(sig2) I(Lsup) I(V1)"
def short_save(s): return re.sub(r"!\.save I\(Lcoil\)[^\r\n]*", SHORT, s)
decks = {}
a = short_save(common(rd("sim_A_reversal_10k_34V_20kHz")))
decks["sim_A_reversal_48V_20kHz"] = a
b = common(rd("sim_B_reversal_100k_34V_20kHz"))
b = must(b, "fsw=20k", "fsw=100k"); b = b.replace("at 20 kHz", "at 100 kHz")
decks["sim_B_reversal_48V_100kHz"] = b
c = common(rd("sim_C_snubber_100k_34V_20kHz"))
decks["sim_C_snubber_48V_20kHz"] = c
d = common(rd("sim_D_steady_power_34V_20kHz"))
decks["sim_D_steady_48V_20kHz"] = d
decks["sim_D_steady_48V_fsweep"] = must(d, "!.param fsw=20k", "!.step param fsw list 10k 20k 100k").replace("at 20 kHz and 100 kHz", "at 10, 20 and 100 kHz")
for ax, (R, L, I) in AX.items():
    rl = "Lc=%s Rc=%s" % (L, R)
    s = must(a, "Lc=21.0m Rc=8", rl); s = must(s, "I0=-3.12 I1=3.12", "I0=-%s I1=%s" % (I, I))
    s = s.replace("Z AXIS", "%s AXIS (Rev B, hot), 100 uT current" % ax).replace("-3.12 A to +3.12 A", "-%s A to +%s A" % (I, I))
    decks["sim_A_reversal_48V_20kHz_%s_100uT" % ax] = s
    for tag, cmd in (("100uT", I), ("Imax", 6.0)):
        s = must(d, "Lc=21.0m Rc=8", rl); s = must(s, "I0=3.12 I1=3.12", "I0=%s I1=%s" % (cmd, cmd))
        s = must(s, "tsave=1m tstop=2m dtmax={T/200}", "tsave=14m tstop=15m dtmax={T/200}")
        s = s.replace("Z AXIS", "%s AXIS (Rev B, hot)" % ax)
        decks["sim_D_steady_48V_20kHz_%s_%s" % (ax, tag)] = s
s = must(c, "Lc=21.0m Rc=8", "Lc=21.6m Rc=11.1"); s = must(s, "I0=3.12 I1=3.12", "I0=3.27 I1=3.27")
s = must(s, "tsave=0.5m tstop=1.5m dtmax=5n", "tsave=14m tstop=15m dtmax=5n").replace("Z AXIS", "Z AXIS (Rev B, 11.1 ohm hot)")
decks["sim_C_snubber_48V_20kHz_Z_100uT"] = s
# 51 V (maximum supply) at the Z 100 uT current
s = decks["sim_D_steady_48V_20kHz_Z_100uT"].replace("Vbus=48", "Vbus=51").replace("48 V SUPPLY", "51 V SUPPLY (maximum)").replace("DRV8262, 48 V,", "DRV8262, 51 V,")
decks["sim_D_steady_51V_20kHz_Z_100uT"] = s
# current-limit case: 6.49 A (ITRIP) cannot flow in the real coils from 48 V, so a 2 ohm load is used to load the driver at that current
s = must(d, "Lc=21.0m Rc=8", "Lc=21.6m Rc=2"); s = must(s, "I0=3.12 I1=3.12", "I0=6.49 I1=6.49")
s = s.replace("Z AXIS", "CURRENT-LIMIT CASE 6.49 A INTO 2 OHM").replace("steady 3.12 A", "steady 6.49 A")
decks["sim_D_steady_48V_20kHz_Ilimit_6A49"] = s
os.makedirs(OUT, exist_ok=True); os.makedirs(RUN, exist_ok=True)
for n, t in decks.items():
    if only and n not in only: continue
    open(os.path.join(OUT, n + ".asc"), "wb").write(t.encode("latin-1"))
    shutil.copy(os.path.join(OUT, n + ".asc"), os.path.join(RUN, n + ".asc"))
    print(n)
