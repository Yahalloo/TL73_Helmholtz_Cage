# TL-73 Helmholtz cage coil driver, PCB V2.0: "M3" open test-bench enclosure (Fusion script, 2026-12-03)
#
# What it is: an open frame in the style of an open-air PC test bench. No side walls and no lid.
#   - Base plate with chamfered corners. The shield PCB stands on four M3 x 25 mm hex standoffs with the Nucleo under it.
#     Every label is engraved in the top of the plate beside the connector it belongs to.
#   - Fan bracket (part of the base plate) on the left edge: 40 x 40 x 10 mm fan blowing across the board, along the row
#     of the three DRV8262 drivers. Nothing sits above the board, so every part and test point can be probed from the top.
#   - Control console (separate print, four pillars, bolted on from below) at the front right: EAO 51-256.025 stop switch
#     and three Lumex SSI-LXH312 status LEDs, a short lead away from J204 and J203 / J207 / J208.
#   - No panel connectors: the banana jacks, coil terminals, JST headers and the Nucleo USB are used directly.
#
# How to run (no dialogs, one run does everything):
#   Fusion > Utilities > Text Commands, switch the box to "Py", then paste the one line
#       exec(open(r"<full path of this file>").read())
#   or add the file under Utilities > Scripts and Add-Ins and press Run.
# It opens a new design, builds the parts, imports the board and Nucleo STEP models, and writes into OUT_DIR:
#   M3_enclosure/TL73_M3_Base_Plate.stl / .step      print flat, labels up
#   M3_enclosure/TL73_M3_Console.stl / .step         print upside down (panel on the bed, pillars up)
#   M3_enclosure/TL73_M3_Assembly.step, TL73_M3_Enclosure.f3d
#   M3_enclosure/views/*.png                         pictures for the report
#   M3_enclosure/m3_build_log.txt                    sizes, clearances, interference check, anything that failed
#
# Coordinates: mm, origin = centre of the shield PCB, +Y = Nucleo USB end (48 V jacks), -Y = coil jacks, z = 0 = underside
# of the base plate. Fusion's own unit is cm, hence the factor mm = 0.1.
import adsk.core, adsk.fusion, traceback, os, math

OUT_ROOT = r"D:\GoogleDrive_Personal\Documents\Uni Courses\Final Year\T1\ELEC 491\Project_Design_Files\Repositry\PCB_V2.0\TL73_Helmholtz_Cage\Mechanical"
OUT_DIR  = os.path.join(OUT_ROOT, "M3_enclosure")
VIEW_DIR = os.path.join(OUT_DIR, "views")
PCB_STEP = os.path.join(OUT_ROOT, "TL73_Shield_PCB_V2.0_KiCad.step")     # kicad-cli pcb export step, origin at the board centre
NUC_STEP = os.path.join(OUT_ROOT, "NUCLEO_G474RE.step")

# ---------------- base plate ----------------
PLATE_T      = 5.0
PLATE_X      = (-94.0, 112.0)
PLATE_Y      = (-100.0, 98.0)
PLATE_CHAMF  = 14.0
FOOT_POS     = [(-80.0, -86.0), (98.0, -86.0), (-80.0, 84.0), (98.0, 84.0)]   # 12.7 mm stick-on rubber feet
FOOT_D, FOOT_DEPTH = 13.2, 0.6
SLOT_X       = [-24.0, -12.0, 0.0, 12.0, 24.0]      # lightening / air slots under the Nucleo
SLOT_W, SLOT_Y = 7.0, (2.0, 38.0)
SLOT2_X      = [-30.0, -18.0, -6.0, 6.0, 18.0, 30.0]    # second row under the driver end of the shield
SLOT2_Y      = (-42.0, -14.0)

# ---------------- board stack (same as TL73_PCB_Mount.py) ----------------
STANDOFF_H   = 25.0          # M3 hex standoffs under the shield
NUC_STANDOFF_H = 12.0        # M3 hex standoffs under the Nucleo
HEX_AF       = 5.5
M3_CLEAR_D   = 3.4
CBORE_D      = 6.5           # screw heads go in from below
CBORE_DEPTH  = 2.5
PCB_T        = 1.6
HOLES        = [(-46.0, 45.5), (46.0, 45.5), (-46.0, -22.5), (46.0, -22.5)]     # H101..H104
BOARD_HALF   = 49.55
NUC_W, NUC_L, NUC_T = 70.0, 82.5, 1.644
NUC_Y_TOP    = 74.5
STACK_GAP    = 11.04
NUC_HOLES    = [(43.89, 2.5), (10.87, 54.57), (59.13, 53.3)]
# KiCad's STEP export puts some EasyEDA models in the wrong place. Offsets found for the V1.0 export; the names that
# are new in V2.0 are only reported in the log (section "model positions") so they can be added here if needed.
MODEL_FIXES  = {"ANT-TH_L33.0-W12.0": (-9.71, 0.0, 6.55)}
CAP_POS      = [(-44.0, -10.3), (-11.4, -10.3), (21.2, -10.3), (19.0, 23.6)]     # C307, C407, C507, C1201
CAP_D, CAP_H = 10.0, 20.0     # the real 330 uF capacitors are 20 mm tall (the EasyEDA model is 16 mm)
DRIVER_POS   = [(-29.2, -13.4), (3.4, -13.4), (36.0, -13.4)]                     # U301, U401, U501

# ---------------- fan bracket (left edge, air goes +x across the drivers) ----------------
FAN_SIZE, FAN_T = 40.0, 10.0
FAN_HOLE_D   = 38.0
FAN_PITCH, FAN_SCREW_D = 32.0, 3.4
FAN_Y        = -13.4                      # in line with the three drivers
FAN_BELOW_BOARD = 4.0                     # fan lower edge this far below the board top, so some air goes under the shield
BRK_X        = (-66.0, -61.0)             # bracket slab, 5 mm thick
BRK_MARGIN   = 4.0                        # slab around the fan outline
RIB_T        = 3.0
RIB_REACH    = 20.0                       # gusset foot length on the outer side
GUARD_T      = 2.0                        # Qualtek 08149 wire guard, drawn as a 2 mm plate

# ---------------- control console (front right) ----------------
CON_X        = (58.0, 106.0)
CON_Y        = (-62.0, 2.0)
CON_Z        = 62.0                       # top of the panel
CON_T        = 3.0                        # panel thickness (EAO 1 to 3 mm; the LEDs get a recess to 2 mm)
CON_CHAMF    = 5.0
POST         = 9.0
POST_INSET   = 3.0
INSERT_D, INSERT_L = 4.0, 7.0             # M3 heat-set insert, 5.7 mm long, pressed into the foot of each pillar
SCREW_RELIEF_D, SCREW_RELIEF_L = 3.2, 12.0
STOP_XY      = (82.0, -42.0)
STOP_HOLE_D  = 16.4                       # 16.2 + 0.2 for printing (EAO drawing)
STOP_LUG_W   = 1.5                        # anti-rotation lug, 1.6 to 1.7 on the drawing, filed to fit
STOP_LUG_GAP = 15.2                       # lug face to the far side of the hole
STOP_HEAD_D, STOP_HEAD_L, STOP_DEPTH = 24.5, 19.0, 26.3
LED_HOLE_D   = 4.4                        # distributors give 4.0 and 4.42 mm for the Lumex hole: open with a drill if tight
LED_PANEL_T  = 2.0                        # Lumex panel thickness 2.5 mm max
LED_RECESS_D = 10.0
LED_Y        = -17.0
LEDS         = [("IDLE", 68.0), ("RUN", 82.0), ("FAULT", 96.0)]

# ---------------- labels ----------------
TEXT_H       = 5.0
TEXT_DEPTH   = 0.6
FONT         = "Arial"
LOGO_C       = (-72.0, -70.0)
LOGO_W       = 30.0
# (text, x centre, baseline y, height, half length of the text path)
PLATE_LABELS = [
    ("X+", -40.1, -74.0, 5.0, 8), ("X-", -25.1, -74.0, 5.0, 8), ("Y+", -7.5, -74.0, 5.0, 8), ("Y-", 7.5, -74.0, 5.0, 8),
    ("Z+", 25.1, -74.0, 5.0, 8), ("Z-", 40.1, -74.0, 5.0, 8),
    ("COIL X", -32.6, -83.0, 4.0, 14), ("COIL Y", 0.0, -83.0, 4.0, 14), ("COIL Z", 32.6, -83.0, 4.0, 14),
    ("TL-73 HELMHOLTZ CAGE COIL DRIVER   PCB V2.0", 5.0, -95.0, 4.5, 80),
    ("GND", -19.0, 79.0, 5.0, 10), ("+48V", 19.0, 79.0, 5.0, 11), ("USB", 0.0, 79.0, 4.0, 7),
    ("48 V DC IN   51 V MAX", 0.0, 89.0, 4.5, 45),
    ("NTC X", -72.0, 33.2, 4.0, 14), ("NTC Y", -72.0, 26.2, 4.0, 14), ("NTC Z", -72.0, 19.2, 4.0, 14),
    ("MAG I2C", -72.0, 12.0, 4.0, 16), ("FAN", -80.0, -47.0, 4.0, 9),
    ("SPARE IO", 68.0, 31.0, 4.0, 16), ("LED IDLE", 68.0, 21.2, 4.0, 16), ("LED RUN", 68.0, 14.2, 4.0, 16),
    ("LED FAULT", 68.0, 7.2, 4.0, 16),
    ("STOP + STATUS", 82.0, -70.0, 4.0, 24),
]

mm = 0.1
VI = adsk.core.ValueInput
P3 = adsk.core.Point3D
NEW  = adsk.fusion.FeatureOperations.NewBodyFeatureOperation
JOIN = adsk.fusion.FeatureOperations.JoinFeatureOperation
CUT  = adsk.fusion.FeatureOperations.CutFeatureOperation
log = []

def flush():
    try:
        with open(os.path.join(OUT_DIR, "m3_build_log.txt"), "w") as fh:
            fh.write("\n".join(log))
            fh.write("\n\nsummary: %d steps ok, %d failed\n" % (sum(1 for l in log if l.startswith("ok ")), sum(1 for l in log if l.startswith("FAIL"))))
    except Exception:
        pass

def step(name, fn):
    # every feature is its own step: if one fails the rest still builds and the log says which one
    try:
        r = fn()
        log.append("ok    " + name + ("" if r is None or not isinstance(r, str) else ": " + r))
        flush()
        return True
    except Exception:
        log.append("FAIL  " + name + "\n" + traceback.format_exc())
        flush()
        return False

def profs(sk):
    c = adsk.core.ObjectCollection.create()
    for p in sk.profiles:
        c.add(p)
    return c

def extrude(comp, sk, z0, h, op, bodies=None, what=None):
    exts = comp.features.extrudeFeatures
    inp = exts.createInput(what if what else profs(sk), op)
    inp.startExtent = adsk.fusion.OffsetStartDefinition.create(VI.createByReal(z0 * mm))
    inp.setDistanceExtent(False, VI.createByReal(h * mm))
    if bodies:
        inp.participantBodies = bodies
    return exts.add(inp)

def sketch(comp, name):
    sk = comp.sketches.add(comp.xYConstructionPlane)
    sk.name = name
    return sk

def circles(sk, pts, d):
    for (x, y) in pts:
        sk.sketchCurves.sketchCircles.addByCenterRadius(P3.create(x * mm, y * mm, 0), d / 2.0 * mm)

def rect(sk, x0, y0, x1, y1):
    sk.sketchCurves.sketchLines.addTwoPointRectangle(P3.create(x0 * mm, y0 * mm, 0), P3.create(x1 * mm, y1 * mm, 0))

def poly(sk, pts):
    L = sk.sketchCurves.sketchLines
    n = len(pts)
    for i in range(n):
        a, b = pts[i], pts[(i + 1) % n]
        L.addByTwoPoints(P3.create(a[0] * mm, a[1] * mm, 0), P3.create(b[0] * mm, b[1] * mm, 0))

def octagon(x0, y0, x1, y1, c):
    return [(x0 + c, y0), (x1 - c, y0), (x1, y0 + c), (x1, y1 - c), (x1 - c, y1), (x0 + c, y1), (x0, y1 - c), (x0, y0 + c)]

def ring_profiles(sk):
    # profiles with a hole in them (outline minus inner circle)
    c = adsk.core.ObjectCollection.create()
    for pr in sk.profiles:
        if pr.profileLoops.count > 1:
            c.add(pr)
    return c

OCC = {}
def new_comp(root, name):
    occ = root.occurrences.addNewComponent(adsk.core.Matrix3D.create())
    occ.component.name = name
    OCC[name] = occ
    return occ.component

class WallSketch:
    # sketch on a plane at x = v, y = v or z = v; points are given in model mm
    def __init__(self, comp, axis, v, name):
        base = {"x": comp.yZConstructionPlane, "y": comp.xZConstructionPlane, "z": comp.xYConstructionPlane}[axis]
        idx = {"x": 0, "y": 1, "z": 2}[axis]
        self.sk = None
        for sign in (1, -1):
            pin = comp.constructionPlanes.createInput()
            pin.setByOffset(base, VI.createByReal(sign * v * mm))
            pl = comp.constructionPlanes.add(pin)
            sk = comp.sketches.add(pl)
            o = sk.sketchToModelSpace(P3.create(0, 0, 0)).asArray()
            if abs(o[idx] - v * mm) < 1e-6:
                self.sk = sk
                break
            sk.deleteMe(); pl.deleteMe()
        self.sk.name = name
        self.comp = comp
        self.plane = pl
    def again(self, name):
        w = WallSketch.__new__(WallSketch)
        w.comp, w.plane = self.comp, self.plane
        w.sk = self.comp.sketches.add(self.plane)
        w.sk.name = name
        return w
    def p(self, x, y, z):
        q = self.sk.modelToSketchSpace(P3.create(x * mm, y * mm, z * mm))
        return P3.create(q.x, q.y, 0)
    def circle(self, c, d):
        self.sk.sketchCurves.sketchCircles.addByCenterRadius(self.p(*c), d / 2.0 * mm)
    def quad(self, pts):
        self.poly(pts)
    def poly(self, pts):
        L = self.sk.sketchCurves.sketchLines
        q = [self.p(*a) for a in pts]
        n = len(q)
        for k in range(n):
            if q[k].distanceTo(q[(k + 1) % n]) > 1e-7:
                L.addByTwoPoints(q[k], q[(k + 1) % n])
    def _sym(self, op, total, body=None, what=None):
        exts = self.comp.features.extrudeFeatures
        inp = exts.createInput(what if what else profs(self.sk), op)
        inp.setSymmetricExtent(VI.createByReal(total * mm), True)
        if body:
            inp.participantBodies = [body]
        return exts.add(inp)
    def solid(self, total, name=None, what=None):
        f = self._sym(NEW, total, None, what)
        if name:
            for i in range(f.bodies.count):
                f.bodies.item(i).name = name
        return f
    def join(self, body, total):
        return self._sym(JOIN, total, body)
    def cut(self, body, total, what=None):
        return self._sym(CUT, total, body, what)
    def label(self, body, text, a, b, height):
        # engraved text on a z plane, read from the -y side; a (left) to b (right) is the baseline
        try:
            sk = self.sk
            ln = sk.sketchCurves.sketchLines.addByTwoPoints(self.p(*a), self.p(*b))
            ln.isConstruction = True
            ti = sk.sketchTexts.createInput2(text, height * mm)
            ti.setAsAlongPath(ln, True, adsk.core.HorizontalAlignments.CenterHorizontalAlignment, 0)
            ti.fontName = FONT
            t = sk.sketchTexts.add(ti)
            self.cut(body, 2 * TEXT_DEPTH, t)
            return True
        except Exception:
            log.append("FAIL  label '%s'\n%s" % (text, traceback.format_exc()))
            return False

APPEAR = {}
def appearance(design, key):
    if key in APPEAR:
        return APPEAR[key]
    names = {"red": ["Paint - Enamel Glossy (Red)", "Plastic - Glossy (Red)"],
             "black": ["Paint - Enamel Glossy (Black)", "Plastic - Glossy (Black)"],
             "grey": ["Plastic - Matte (Gray)", "Paint - Enamel Glossy (Grey)", "Plastic - Glossy (Gray)"],
             "orange": ["Plastic - Glossy (Orange)", "Paint - Enamel Glossy (Orange)", "Plastic - Matte (Yellow)"],
             "metal": ["Nickel - Polished", "Steel - Satin", "Aluminum - Satin"]}[key]
    app = adsk.core.Application.get()
    found = None
    for lib in app.materialLibraries:
        for nme in names:
            try:
                a = lib.appearances.itemByName(nme)
            except Exception:
                a = None
            if a:
                try:
                    found = design.appearances.addByCopy(a, "TL73_" + key)
                except Exception:
                    found = design.appearances.itemByName("TL73_" + key)
                break
        if found:
            break
    APPEAR[key] = found
    return found

def paint_body(design, body, colour):
    try:
        ap = appearance(design, colour)
        if ap:
            body.appearance = ap
    except Exception:
        pass

def paint(design, feat, colour, name=None):
    for k in range(feat.bodies.count):
        if name:
            feat.bodies.item(k).name = name
        paint_body(design, feat.bodies.item(k), colour)

def stroke_quads(pts, w, closed=False):
    out = []
    n = len(pts)
    for i in range(n if closed else n - 1):
        (x0, y0), (x1, y1) = pts[i], pts[(i + 1) % n]
        dx, dy = x1 - x0, y1 - y0
        L = math.hypot(dx, dy)
        if L < 1e-6:
            continue
        ux, uy = dx / L, dy / L
        e = 0.35 * w
        ax, ay, bx, by = x0 - ux * e, y0 - uy * e, x1 + ux * e, y1 + uy * e
        nx, ny = -uy * w / 2, ux * w / 2
        out.append([(ax + nx, ay + ny), (bx + nx, by + ny), (bx - nx, by - ny), (ax - nx, ay - ny)])
    return out

def logo_quads():
    # TL-73 team logo as strokes: wire cube (the cage), small cube (the CubeSat), two rings
    s = LOGO_W / 720.0
    def T(p):
        return (LOGO_C[0] + (p[0] - 360.0) * s, LOGO_C[1] - (p[1] - 330.0) * s)
    groups = []
    top, ul, ur, ll, lr, bot, front, back = (360, 95), (118, 185), (602, 185), (118, 510), (602, 510), (360, 600), (360, 270), (360, 425)
    edges = [(top, ul), (top, ur), (ul, ll), (ur, lr), (ll, bot), (lr, bot), (front, ul), (front, ur), (front, bot), (back, top), (back, ll), (back, lr)]
    for a, b in edges:
        groups.append(stroke_quads([T(a), T(b)], 0.9))
    c = [(345, 300), (277, 330), (277, 408), (345, 440), (413, 408), (413, 330)]
    for i in range(6):
        groups.append(stroke_quads([T(c[i]), T(c[(i + 1) % 6])], 0.8))
    for a in ((277, 330), (413, 330), (345, 440)):
        groups.append(stroke_quads([T((345, 362)), T(a)], 0.8))
    for (cx, cy, rx, ry) in ((360, 360, 345, 105), (360, 330, 115, 315)):
        N = 72
        ring = [T((cx + rx * math.cos(2 * math.pi * i / N), cy + ry * math.sin(2 * math.pi * i / N))) for i in range(N)]
        q = stroke_quads(ring, 1.2, True)
        for k in range(3):
            groups.append(q[k::3])
    return groups

def bbox_mm(ent):
    bb = ent.boundingBox
    a, b = bb.minPoint, bb.maxPoint
    return (a.x * 10, a.y * 10, a.z * 10, b.x * 10, b.y * 10, b.z * 10)

def fmt_bb(b):
    return "x %.1f..%.1f  y %.1f..%.1f  z %.1f..%.1f" % (b[0], b[3], b[1], b[4], b[2], b[5])

def run(context):
    app = adsk.core.Application.get()
    plate = console = None
    try:
        os.makedirs(VIEW_DIR, exist_ok=True)
        app.documents.add(adsk.core.DocumentTypes.FusionDesignDocumentType)
        design = adsk.fusion.Design.cast(app.activeProduct)
        design.designType = adsk.fusion.DesignTypes.ParametricDesignType
        root = design.rootComponent

        z_shield = PLATE_T + STANDOFF_H            # underside of the shield PCB
        z_top = z_shield + PCB_T                   # top of the shield PCB
        z_nuc_top = z_shield - STACK_GAP
        nuc_y_bot = NUC_Y_TOP - NUC_L
        nh = [(x - NUC_W / 2, y + nuc_y_bot) for (x, y) in NUC_HOLES]
        fan_z = z_top - FAN_BELOW_BOARD + FAN_SIZE / 2      # fan centre height
        brk_y = (FAN_Y - FAN_SIZE / 2 - BRK_MARGIN, FAN_Y + FAN_SIZE / 2 + BRK_MARGIN)
        brk_top = fan_z + FAN_SIZE / 2 + BRK_MARGIN
        px = [CON_X[0] + POST_INSET + POST / 2, CON_X[1] - POST_INSET - POST / 2]
        py = [CON_Y[0] + POST_INSET + POST / 2, CON_Y[1] - POST_INSET - POST / 2]
        posts = [(x, y) for x in px for y in py]
        log.append("M3 open test-bench enclosure, PCB V2.0")
        log.append("heights (mm above the underside of the plate): plate top %.1f, shield underside %.1f, shield top %.1f, "
                   "Nucleo top %.2f, fan centre %.1f, bracket top %.1f, console top %.1f" % (PLATE_T, z_shield, z_top, z_nuc_top, fan_z, brk_top, CON_Z))

        # ================= BASE PLATE =================
        pc = new_comp(root, "M3_Base_Plate")
        sk = sketch(pc, "Plate_Outline")
        poly(sk, octagon(PLATE_X[0], PLATE_Y[0], PLATE_X[1], PLATE_Y[1], PLATE_CHAMF))
        plate = extrude(pc, sk, 0, PLATE_T, NEW).bodies.item(0)
        plate.name = "TL73_M3_Base_Plate"

        def f_bracket():
            s = sketch(pc, "Fan_Bracket")
            rect(s, BRK_X[0], brk_y[0], BRK_X[1], brk_y[1])
            extrude(pc, s, PLATE_T - 0.5, brk_top - PLATE_T + 0.5, JOIN, [plate])
        step("fan bracket slab", f_bracket)

        def f_ribs():
            for k, yr in enumerate((brk_y[0] + RIB_T / 2, brk_y[1] - RIB_T / 2)):
                w = WallSketch(pc, "y", yr, "Fan_Bracket_Rib_%d" % k)
                w.poly([(BRK_X[0] + 1.0, yr, PLATE_T - 0.5), (BRK_X[0] - RIB_REACH, yr, PLATE_T - 0.5),
                        (BRK_X[0] - RIB_REACH, yr, PLATE_T + 3.0), (BRK_X[0] + 1.0, yr, fan_z + 6.0)])
                w.join(plate, RIB_T)
        step("fan bracket gussets", f_ribs)

        def f_fan_holes():
            xm = (BRK_X[0] + BRK_X[1]) / 2
            w = WallSketch(pc, "x", xm, "Fan_Opening")
            w.circle((xm, FAN_Y, fan_z), FAN_HOLE_D)
            for sy in (-1, 1):
                for sz in (-1, 1):
                    w.circle((xm, FAN_Y + sy * FAN_PITCH / 2, fan_z + sz * FAN_PITCH / 2), FAN_SCREW_D)
            w.cut(plate, (BRK_X[1] - BRK_X[0]) + 2.0)
        step("fan opening 38 mm and four M3 holes on 32 mm", f_fan_holes)

        def f_mount_holes():
            pts = HOLES + nh + posts
            s = sketch(pc, "Screw_Holes"); circles(s, pts, M3_CLEAR_D)
            extrude(pc, s, 0, PLATE_T, CUT, [plate])
            s = sketch(pc, "Screw_Counterbores"); circles(s, pts, CBORE_D)
            extrude(pc, s, 0, CBORE_DEPTH, CUT, [plate])
            return "%d holes: 4 shield, 3 Nucleo, 4 console" % len(pts)
        step("M3 screw holes with counterbores from below", f_mount_holes)

        def f_feet():
            s = sketch(pc, "Feet_Recesses"); circles(s, FOOT_POS, FOOT_D)
            extrude(pc, s, 0, FOOT_DEPTH, CUT, [plate])
        step("recesses for four stick-on feet", f_feet)

        def f_slots():
            s = sketch(pc, "Slots_Under_Nucleo")
            for x in SLOT_X:
                rect(s, x - SLOT_W / 2, SLOT_Y[0], x + SLOT_W / 2, SLOT_Y[1])
            for x in SLOT2_X:
                rect(s, x - SLOT_W / 2, SLOT2_Y[0], x + SLOT_W / 2, SLOT2_Y[1])
            extrude(pc, s, 0, PLATE_T, CUT, [plate])
        step("lightening and air slots under the board", f_slots)

        def f_labels():
            n = 0
            wt = None
            for i, (txt, cx, by, h, half) in enumerate(PLATE_LABELS):
                wt = WallSketch(pc, "z", PLATE_T, "Plate_Text_0") if wt is None else wt.again("Plate_Text_%d" % i)
                if wt.label(plate, txt, (cx - half, by, PLATE_T), (cx + half, by, PLATE_T), h):
                    n += 1
            return "%d of %d labels engraved" % (n, len(PLATE_LABELS))
        step("labels on the base plate", f_labels)

        def f_logo():
            w0 = WallSketch(pc, "z", PLATE_T, "Logo_0")
            for gi, quads in enumerate(logo_quads()):
                w = w0 if gi == 0 else w0.again("Logo_%d" % gi)
                for q in quads:
                    w.quad([(p[0], p[1], PLATE_T) for p in q])
                w.cut(plate, 2 * TEXT_DEPTH)
        step("team logo", f_logo)
        paint_body(design, plate, "black")

        # ================= CONTROL CONSOLE =================
        cc = new_comp(root, "M3_Console")
        sk = sketch(cc, "Console_Panel")
        poly(sk, octagon(CON_X[0], CON_Y[0], CON_X[1], CON_Y[1], CON_CHAMF))
        console = extrude(cc, sk, CON_Z - CON_T, CON_T, NEW).bodies.item(0)
        console.name = "TL73_M3_Console"

        def f_posts():
            s = sketch(cc, "Console_Pillars")
            for (x, y) in posts:
                rect(s, x - POST / 2, y - POST / 2, x + POST / 2, y + POST / 2)
            extrude(cc, s, PLATE_T, CON_Z - PLATE_T - 0.5, JOIN, [console])
            s = sketch(cc, "Insert_Holes"); circles(s, posts, INSERT_D)
            extrude(cc, s, PLATE_T, INSERT_L, CUT, [console])
            s = sketch(cc, "Screw_Relief"); circles(s, posts, SCREW_RELIEF_D)
            extrude(cc, s, PLATE_T, SCREW_RELIEF_L, CUT, [console])
        step("console pillars with M3 heat-set insert holes", f_posts)

        def f_stop():
            x, y = STOP_XY
            s = sketch(cc, "Stop_Switch_Hole"); circles(s, [(x, y)], STOP_HOLE_D)
            extrude(cc, s, CON_Z - CON_T, CON_T, CUT, [console])
            x_face = x - STOP_HOLE_D / 2 + STOP_LUG_GAP
            s = sketch(cc, "Stop_Switch_Lug")
            rect(s, x_face, y - STOP_LUG_W / 2, x + STOP_HOLE_D / 2 + 0.6, y + STOP_LUG_W / 2)
            extrude(cc, s, CON_Z - CON_T, CON_T, JOIN, [console])
        step("stop switch hole 16.4 mm with anti-rotation lug", f_stop)

        def f_leds():
            pts = [(x, LED_Y) for (n, x) in LEDS]
            s = sketch(cc, "LED_Recess"); circles(s, pts, LED_RECESS_D)
            extrude(cc, s, CON_Z - CON_T, CON_T - LED_PANEL_T, CUT, [console])
            s = sketch(cc, "LED_Holes"); circles(s, pts, LED_HOLE_D)
            extrude(cc, s, CON_Z - CON_T, CON_T, CUT, [console])
        step("three LED holes 4.4 mm, panel 2 mm at each", f_leds)

        def f_con_text():
            n = 0
            wt = WallSketch(cc, "z", CON_Z, "Console_Text_0")
            for i, (nme, x) in enumerate(LEDS):
                w = wt if i == 0 else wt.again("Console_Text_%d" % i)
                n += 1 if w.label(console, nme, (x - 7, LED_Y + 7.0, CON_Z), (x + 7, LED_Y + 7.0, CON_Z), 3.2) else 0
            w = wt.again("Console_Text_stop")
            n += 1 if w.label(console, "STOP", (STOP_XY[0] - 10, LED_Y - 10.5, CON_Z), (STOP_XY[0] + 10, LED_Y - 10.5, CON_Z), 4.0) else 0
            return "%d of 4" % n
        step("console labels", f_con_text)
        paint_body(design, console, "orange")

        # ================= reference parts (not printed) =================
        def f_standoffs():
            so = new_comp(root, "M3_hex_standoffs_ref")
            r = HEX_AF / math.sqrt(3.0)
            for nm, pts, h in (("Shield_standoff_M3x25", HOLES, STANDOFF_H), ("Nucleo_standoff_M3x12", nh, NUC_STANDOFF_H)):
                s = sketch(so, nm)
                for (cx, cy) in pts:
                    poly(s, [(cx + r * math.cos(math.radians(60 * i)), cy + r * math.sin(math.radians(60 * i))) for i in range(6)])
                paint(design, extrude(so, s, PLATE_T, h, NEW), "metal", nm)
        step("standoffs drawn", f_standoffs)

        def f_fan_model():
            fc = new_comp(root, "Fan_40x40x10_and_guard_ref")
            hs = FAN_SIZE / 2
            for nm, x0, x1, hole, col in (("Fan_Sunon_MF40100V1_frame", BRK_X[0] - FAN_T, BRK_X[0], FAN_HOLE_D - 1.0, "black"),
                                          ("Fan_guard_Qualtek_08149", BRK_X[0] - FAN_T - GUARD_T, BRK_X[0] - FAN_T, FAN_HOLE_D, "metal")):
                xm = (x0 + x1) / 2
                w = WallSketch(fc, "x", xm, nm)
                w.poly([(xm, FAN_Y - hs, fan_z - hs), (xm, FAN_Y + hs, fan_z - hs), (xm, FAN_Y + hs, fan_z + hs), (xm, FAN_Y - hs, fan_z + hs)])
                w.circle((xm, FAN_Y, fan_z), hole)
                paint(design, w.solid(x1 - x0, nm, ring_profiles(w.sk)), col)
        step("fan and guard drawn", f_fan_model)

        def f_controls():
            cp = new_comp(root, "Stop_switch_and_LEDs_ref")
            x, y = STOP_XY
            for part, dia, z0, h, col in (("head", STOP_HEAD_D, CON_Z + 3.0, STOP_HEAD_L - 3.0, "red"), ("bezel", 20.0, CON_Z, 3.0, "black"),
                                          ("body", 16.0, CON_Z - STOP_DEPTH, STOP_DEPTH - CON_T, "black")):
                s = sketch(cp, "Stop_" + part); circles(s, [(x, y)], dia)
                paint(design, extrude(cp, s, z0, h, NEW), col, "EAO_51-256.025_" + part)
            for (nme, lx) in LEDS:
                for part, dia, z0, h in (("bezel", LED_HOLE_D + 2.5, CON_Z, 1.5), ("body", LED_HOLE_D - 0.2, CON_Z - 12.0, 12.0 - CON_T)):
                    s = sketch(cp, "LED_%s_%s" % (nme, part)); circles(s, [(lx, LED_Y)], dia)
                    paint(design, extrude(cp, s, z0, h, NEW), "black", "Lumex_SSI-LXH312_%s_%s" % (nme, part))
        step("stop switch and LEDs drawn", f_controls)

        def f_caps():
            kc = new_comp(root, "Capacitor_330uF_true_height_20mm_ref")
            s = sketch(kc, "Caps"); circles(s, CAP_POS, CAP_D)
            paint(design, extrude(kc, s, z_top, CAP_H, NEW), "grey", "C_330uF_10x20_envelope")
        step("330 uF capacitors drawn at their real 20 mm height", f_caps)

        # ================= board and Nucleo STEP =================
        occs = {}
        def import_step(path, name, dx, dy, dz):
            im = app.importManager
            im.importToTarget(im.createSTEPImportOptions(path), root)
            occ = root.occurrences.item(root.occurrences.count - 1)
            occ.component.name = name
            t = occ.transform
            t.translation = adsk.core.Vector3D.create(dx * mm, dy * mm, dz * mm)
            occ.transform = t
            try:
                if design.snapshots.hasPendingSnapshot:
                    design.snapshots.add()
            except Exception:
                pass
            return occ

        def f_board():
            if not os.path.exists(PCB_STEP):
                raise Exception("missing " + PCB_STEP)
            so = import_step(PCB_STEP, "TL73_Shield_PCB_V2.0", 0, 0, 0)
            occs["board"] = so
            # KiCad writes the STEP in its own page coordinates, so find the bare board (a 1.6 mm thick body about 99 x 99 mm)
            # and move the whole import so that the board centre is at the origin and its underside is on the standoffs.
            found = []
            def find_pcb(o, depth=0):
                for b in o.bRepBodies:
                    bb = bbox_mm(b)
                    if abs((bb[3] - bb[0]) - 2 * BOARD_HALF) < 1.0 and abs((bb[4] - bb[1]) - 2 * BOARD_HALF) < 1.0 and 1.2 < (bb[5] - bb[2]) < 2.0:
                        found.append((b, bb))
                if depth < 3:
                    for c in o.childOccurrences:
                        find_pcb(c, depth + 1)
            find_pcb(so)
            if not found:
                raise Exception("bare board body not found in the STEP import")
            pcb_body, bb = found[0]
            sx, sy, sz = -(bb[0] + bb[3]) / 2, -(bb[1] + bb[4]) / 2, z_shield - bb[2]
            t = so.transform
            t.translation = adsk.core.Vector3D.create(sx * mm, sy * mm, sz * mm)
            so.transform = t
            try:
                if design.snapshots.hasPendingSnapshot:
                    design.snapshots.add()
            except Exception:
                pass
            log.append("    board STEP moved by x %+.2f y %+.2f z %+.2f mm (board centre to the origin, underside to %.1f mm)" % (sx, sy, sz, z_shield))
            # the four mounting holes of the board must sit on the four standoffs
            cyl = []
            for fc in pcb_body.faces:
                g = fc.geometry
                if g.surfaceType == adsk.core.SurfaceTypes.CylinderSurfaceType and 1.4 < g.radius / mm < 1.9:
                    cyl.append((g.origin.x / mm, g.origin.y / mm))
            worst = 0.0
            for hx, hy in ((-46.0, 45.5), (46.0, 45.5), (-46.0, -22.5), (46.0, -22.5)):
                dmin = min([math.hypot(cx - hx, cy - hy) for cx, cy in cyl] or [999.0])
                worst = max(worst, dmin)
            log.append("    board mounting holes against the standoffs: worst offset %.3f mm (%d hole faces found)" % (worst, len(cyl)))
            if worst > 0.2:
                raise Exception("board mounting holes are %.2f mm off the standoffs" % worst)
            fixed = [0]
            report = []
            def walk(comp, ctx, depth=0):
                for native in comp.occurrences:
                    o = native.createForAssemblyContext(ctx)
                    nm = o.component.name
                    hit = None
                    for prefix, off in MODEL_FIXES.items():
                        if nm.startswith(prefix):
                            hit = off
                    if hit:
                        try:
                            m = adsk.core.Matrix3D.create()
                            m.translation = adsk.core.Vector3D.create(hit[0] * mm, hit[1] * mm, hit[2] * mm)
                            m.transformBy(o.transform2)
                            o.transform2 = m
                            fixed[0] += 1
                        except Exception:
                            log.append("model fix failed for " + o.name)
                    if nm.startswith("CAP-TH"):
                        try:
                            o.isLightBulbOn = False
                        except Exception:
                            pass
                    if nm.startswith(("ANT-TH", "CAP-TH", "BUZ-TH", "PWRM-TH", "CONN-TH", "JST", "HTSSOP", "PinSocket")):
                        report.append(o)
                    elif depth < 3 and not hit:
                        walk(native.component, o, depth + 1)
            walk(so.component, so)
            try:
                if design.snapshots.hasPendingSnapshot:
                    design.snapshots.add()
            except Exception:
                pass
            log.append("model positions after the fixes (z is given relative to the shield top, so 0 = sitting on the board):")
            for o in report:
                try:
                    b = bbox_mm(o)
                    log.append("    %-48s centre x %7.2f y %7.2f   x %.1f..%.1f y %.1f..%.1f   z %+.2f..%+.2f" % (
                        o.name, (b[0] + b[3]) / 2, (b[1] + b[4]) / 2, b[0], b[3], b[1], b[4], b[2] - z_top, b[5] - z_top))
                except Exception:
                    pass
            return "repositioned %d models; board %s" % (fixed[0], fmt_bb(bbox_mm(so)))
        step("shield PCB STEP import", f_board)

        def f_nucleo():
            if not os.path.exists(NUC_STEP):
                raise Exception("missing " + NUC_STEP)
            no = import_step(NUC_STEP, "NUCLEO_G474RE_MB1367", -NUC_W / 2, NUC_Y_TOP - NUC_L, z_nuc_top)
            occs["nucleo"] = no
            return fmt_bb(bbox_mm(no))
        step("Nucleo STEP import", f_nucleo)

        # ================= checks =================
        def f_dims():
            for b in (plate, console):
                bb = bbox_mm(b)
                log.append("    %s: %.1f x %.1f x %.1f mm, %.1f cm3, about %.0f g in PETG" % (b.name, bb[3] - bb[0], bb[4] - bb[1], bb[5] - bb[2], b.volume, b.volume * 1.27))
            log.append("    clearance, bracket inner face to the board edge: %.2f mm" % (-BOARD_HALF - BRK_X[1]))
            log.append("    clearance, console pillars to the board edge: %.2f mm" % (px[0] - POST / 2 - BOARD_HALF))
            log.append("    console panel underside above the shield top: %.1f mm (stop switch body needs %.1f mm below the panel top; it has %.1f mm down to the plate)" % (
                CON_Z - CON_T - z_top, STOP_DEPTH, CON_Z - PLATE_T))
            log.append("    fan: lower edge %.1f mm below the shield top, upper edge %.1f mm above it; the 20 mm capacitors end %.1f mm above the shield" % (
                z_top - (fan_z - FAN_SIZE / 2), fan_z + FAN_SIZE / 2 - z_top, CAP_H))
            log.append("    fan axis to driver centres along y: %s mm" % ", ".join("%.1f" % (d[1] - FAN_Y) for d in DRIVER_POS))
            log.append("    Nucleo underside above the plate: %.2f mm (12 mm standoffs)" % (z_nuc_top - NUC_T - PLATE_T))
            log.append("    lead length needed: stop switch to J204 about %.0f mm, LEDs to J203 / J207 / J208 about %.0f mm, fan to J206 about %.0f mm (add slack)" % (
                math.hypot(STOP_XY[0] + 12.9, STOP_XY[1] - 0.6) + 45, math.hypot(LEDS[1][1] - 42.5, LED_Y - 16.0) + 40, math.hypot(-66 + 7.5, FAN_Y - 26.0) + 30))
        step("sizes and clearances", f_dims)

        # ================= exports =================
        def f_export():
            em = design.exportManager
            em.execute(em.createSTLExportOptions(plate, os.path.join(OUT_DIR, "TL73_M3_Base_Plate.stl")))
            em.execute(em.createSTLExportOptions(console, os.path.join(OUT_DIR, "TL73_M3_Console.stl")))
            em.execute(em.createSTEPExportOptions(os.path.join(OUT_DIR, "TL73_M3_Base_Plate.step"), pc))
            em.execute(em.createSTEPExportOptions(os.path.join(OUT_DIR, "TL73_M3_Console.step"), cc))
        step("STL and STEP of the two printed parts", f_export)
        def f_export_asm():
            em = design.exportManager
            em.execute(em.createSTEPExportOptions(os.path.join(OUT_DIR, "TL73_M3_Assembly.step"), root))
            em.execute(em.createFusionArchiveExportOptions(os.path.join(OUT_DIR, "TL73_M3_Enclosure.f3d")))
        step("assembly STEP and f3d", f_export_asm)

        # ================= pictures =================
        def f_views():
            vp = app.activeViewport
            def shot(name, eye, target, up=(0, 0, 1), fit=True):
                c = vp.camera
                c.isSmoothTransition = False
                c.eye = P3.create(*eye)
                c.target = P3.create(*target)
                c.upVector = adsk.core.Vector3D.create(*up)
                c.isFitView = fit
                vp.camera = c
                adsk.doEvents(); vp.refresh(); adsk.doEvents()
                vp.saveAsImageFile(os.path.join(VIEW_DIR, name + ".png"), 2000, 1300)
            ctr = (0.9, 0.0, 3.0)
            shot("m3_iso_front_right", (38, -52, 38), ctr)
            shot("m3_iso_front_left", (-38, -52, 36), ctr)
            shot("m3_iso_back_left", (-38, 52, 38), ctr)
            shot("m3_iso_back_right", (40, 52, 38), ctr)
            shot("m3_top", (0.9, 0, 90), (0.9, 0, 0), (0, 1, 0))
            shot("m3_front", (0.9, -90, 3.5), (0.9, 0, 3.5))
            shot("m3_left_fan_side", (-90, 0, 3.5), (0, 0, 3.5))
            shot("m3_right_console_side", (90, 0, 3.5), (0, 0, 3.5))
            shot("m3_console_close", (18, -18, 15), (8.2, -3.0, 5.5), fit=False)
            shot("m3_fan_close", (-17, -14, 13), (-6, -1.3, 4.5), fit=False)
            # printed parts alone
            for k, o in OCC.items():
                if k not in ("M3_Base_Plate", "M3_Console"):
                    o.isLightBulbOn = False
            for k in ("board", "nucleo"):
                if k in occs:
                    occs[k].isLightBulbOn = False
            shot("m3_printed_parts_iso", (38, -52, 38), ctr)
            shot("m3_printed_parts_top_labels", (0.9, 0, 90), (0.9, 0, 0), (0, 1, 0))
            for k, o in OCC.items():
                o.isLightBulbOn = True
            for k in ("board", "nucleo"):
                if k in occs:
                    occs[k].isLightBulbOn = True
            shot("m3_final", (38, -52, 38), ctr)
            return "13 pictures in " + VIEW_DIR
        step("pictures", f_views)

        # ================= interference (last: it is slow) =================
        def f_interference():
            ents = adsk.core.ObjectCollection.create()
            names = []
            for b in (plate, console):
                ents.add(b); names.append(b.name)
            for k in ("board", "nucleo"):
                if k in occs:
                    ents.add(occs[k]); names.append(occs[k].name)
            inp = design.createInterferenceInput(ents)
            try:
                inp.areCoincidentFacesIncluded = False
            except Exception:
                pass
            res = design.analyzeInterference(inp)
            n = 0
            for i in range(res.count):
                r = res.item(i)
                try:
                    a, b2 = r.entityOne, r.entityTwo
                    an = getattr(a, "name", "?"); bn = getattr(b2, "name", "?")
                    if an in (plate.name, console.name) or bn in (plate.name, console.name):
                        n += 1
                        log.append("    INTERFERENCE %s with %s, %.3f cm3" % (an, bn, r.interferenceBody.volume))
                except Exception:
                    pass
            return "%d results in total, %d involve a printed part (checked: %s)" % (res.count, n, ", ".join(names))
        step("interference check, printed parts against the board and Nucleo", f_interference)
    except Exception:
        log.append("FAILED: " + traceback.format_exc())
    try:
        with open(os.path.join(OUT_DIR, "m3_build_log.txt"), "w") as fh:
            fh.write("\n".join(log))
            fh.write("\n\nsummary: %d steps ok, %d failed\n" % (sum(1 for l in log if l.startswith("ok ")), sum(1 for l in log if l.startswith("FAIL"))))
    except Exception:
        pass
