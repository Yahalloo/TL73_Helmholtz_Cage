import sys, json
sys.path.insert(0, r"pylib")
import numpy as np
MU = 4e-7 * np.pi
def f(z, d): return z * np.arcsinh(z / d) - np.sqrt(z * z + d * d)
def m_par(l1, l2, d):
    # two parallel straight filaments, lengths l1 and l2, centred on each other, distance d
    a1, b1, a2, b2 = -l1 / 2, l1 / 2, -l2 / 2, l2 / 2
    return MU / (4 * np.pi) * (f(b2 - a1, d) - f(b2 - b1, d) - f(a2 - a1, d) + f(a2 - b1, d))
def m_sq(a1, a2, dz, dmin=0.0):
    same = np.sqrt((a1 - a2) ** 2 / 4 + dz * dz); same = np.maximum(same, dmin)
    opp = np.sqrt((a1 + a2) ** 2 / 4 + dz * dz)
    return 4 * (m_par(a1, a2, same) - m_par(a1, a2, opp))
# check against the textbook equal-length formula
l, d = 1.0, 0.01
assert abs(m_par(l, l, d) - MU / (2 * np.pi) * (l * np.arcsinh(l / d) - np.sqrt(l * l + d * d) + d)) < 1e-12
RW = 1.024e-3 / 2          # 18 AWG bare copper radius
GMR = RW * np.exp(-0.25)
RHO20, ALPHA = 1.724e-8, 0.00393
def pack(side, nax, nrad, wax, wrad):
    # turn centres: nax along the coil axis, nrad layers outward; side = mean side of the pack
    za = (np.arange(nax) - (nax - 1) / 2) * (wax / nax)
    ra = (np.arange(nrad) - (nrad - 1) / 2) * (wrad / nrad)
    Z, R = np.meshgrid(za, ra)
    return side + 2 * R.ravel(), Z.ravel()
out = {}
for ax, side, sp in (("X", 1.361, 0.7225), ("Y", 1.445, 0.767), ("Z", 1.529, 0.850)):
    r = {}
    for name, (nax, nrad, wax, wrad) in (("14 mm along the axis, 4 mm radial (10 x 4 turns)", (10, 4, 14e-3, 4e-3)),
                                         ("4 mm along the axis, 14 mm radial (4 x 10 turns)", (4, 10, 4e-3, 14e-3))):
        a, z = pack(side, nax, nrad, wax, wrad)
        A1, A2 = np.meshgrid(a, a); Z1, Z2 = np.meshgrid(z, z)
        Ms = m_sq(A1, A2, Z1 - Z2, GMR)          # i == j gives the single-turn self inductance through the GMR
        L1 = Ms.sum()
        M12 = m_sq(A1, A2, Z1 - Z2 + sp).sum()
        r[name] = {"L_one_coil_mH": L1 * 1e3, "M_between_coils_mH": M12 * 1e3, "L_pair_series_aiding_mH": 2 * (L1 + M12) * 1e3, "k": M12 / L1}
    # closed form for one coil: N^2 * (2 mu0 a / pi) * (ln(a / R) - 0.774), R = 0.2235 * (b + c)
    Rg = 0.2235 * (14e-3 + 4e-3)
    r["closed_form_one_coil_mH"] = 1600 * 2 * MU * side / np.pi * (np.log(side / Rg) - 0.774) * 1e3
    wire = 2 * 40 * 4 * side
    R20 = RHO20 * wire / (np.pi * RW ** 2)
    r["wire_length_pair_m"] = wire; r["R_pair_20C_ohm"] = R20; r["R_pair_40C_ohm"] = R20 * (1 + ALPHA * 20)
    out[ax] = r
print(json.dumps(out, indent=1))
