"""Manim scenes for the 42 `matrix` project -- exercises 08 to 15."""

from manim import *
import copy
import numpy as np

FONT = "DejaVu Sans"
MONO = "DejaVu Sans Mono"


def T(txt, size=24, color=WHITE, mono=False, weight=NORMAL):
    return Text(str(txt), font=MONO if mono else FONT, font_size=size,
                color=color, weight=weight)


def title(scene, main, sub=None):
    t = T(main, 30, WHITE, weight=BOLD).to_edge(UP, buff=0.28)
    scene.play(FadeIn(t, shift=DOWN * 0.15), run_time=0.5)
    if sub:
        s = T(sub, 20, GREY_B).next_to(t, DOWN, buff=0.10)
        scene.play(FadeIn(s), run_time=0.35)
        return VGroup(t, s)
    return VGroup(t)


def caption(scene, txt, color=GREY_A, size=22, keep=None):
    """Show a bottom caption, replacing whatever caption is currently up."""
    c = T(txt, size, color).to_edge(DOWN, buff=0.25)
    old = getattr(scene, "_cap", None)
    if old is not None and old in scene.mobjects:
        scene.play(FadeOut(old), FadeIn(c), run_time=0.35)
    else:
        scene.play(FadeIn(c), run_time=0.35)
    scene._cap = c
    return c


def make_grid(mat, cw=0.72, ch=0.58, fs=25, color=WHITE):
    rows, cols = len(mat), len(mat[0])
    rects, texts = [], []
    for i in range(rows):
        rr, rt = [], []
        for j in range(cols):
            r = Rectangle(width=cw, height=ch, stroke_width=1.4,
                          stroke_color=GREY_B)
            r.move_to(RIGHT * (j - (cols - 1) / 2) * cw
                      + DOWN * (i - (rows - 1) / 2) * ch)
            rr.append(r)
            rt.append(T(mat[i][j], fs, color, mono=True).move_to(r))
        rects.append(rr)
        texts.append(rt)
    grp = VGroup(*[x for row in rects for x in row],
                 *[x for row in texts for x in row])
    return grp, rects, texts


# ------------------------------------------------------------------ ex 08 --
class Ex08(Scene):
    def construct(self):
        title(self, "Ex 08  Trace",
              "sum of the diagonal = sum of the eigenvalues")

        A = [[1, 2], [3, 4]]
        B = [[5, 6], [7, 8]]
        AB = [[19, 22], [43, 50]]
        BA = [[23, 34], [31, 46]]

        def panel(x, L, R, res, dot_color):
            gl, rl, tl = make_grid(L, 0.55, 0.45, 20, YELLOW)
            gr, rr, tr_ = make_grid(R, 0.55, 0.45, 20, TEAL)
            gs, rs, ts = make_grid(res, 0.55, 0.45, 20, ORANGE)
            mul = T("x", 26, GREY_A)
            eq = T("=", 26, GREY_A)
            # lay out: L x R = S
            box = VGroup(gl, mul, gr, eq, gs).arrange(RIGHT, buff=0.28)
            box.move_to(RIGHT * x + UP * 0.5)
            return box, rl, tl, rs, ts

        b1, rA, tA, rC, tC = panel(-3.3, A, B, AB, YELLOW)
        b2, rB, tB, rD, tD = panel(3.3, B, A, BA, YELLOW)
        lab1 = T("A x B", 20, GREY_B).next_to(b1, UP, buff=0.15)
        lab2 = T("B x A", 20, GREY_B).next_to(b2, UP, buff=0.15)
        self.play(FadeIn(VGroup(b1, b2, lab1, lab2)), run_time=0.6)

        h1 = VGroup(*[SurroundingRectangle(VGroup(rC[i][i], tC[i][i]),
                                           color=ORANGE, buff=0.02,
                                           stroke_width=2) for i in range(2)])
        h2 = VGroup(*[SurroundingRectangle(VGroup(rD[i][i], tD[i][i]),
                                           color=ORANGE, buff=0.02,
                                           stroke_width=2) for i in range(2)])
        self.play(Create(h1), Create(h2), run_time=0.6)
        s1 = T("tr = 19 + 50 = 69", 22, ORANGE).next_to(b1, DOWN, buff=0.55)
        s2 = T("tr = 23 + 46 = 69", 22, ORANGE).next_to(b2, DOWN, buff=0.55)
        self.play(FadeIn(s1), FadeIn(s2), run_time=0.5)
        eqm = T("tr(A x B)  =  tr(B x A)", 28, WHITE).move_to(DOWN * 2.6)
        self.play(FadeIn(eqm), run_time=0.5)
        caption(self, "Similarity invariant: tr(P A P^-1) = tr(A) = sum of eigenvalues")
        self.wait(1.0)


# ------------------------------------------------------------------ ex 09 --
class Ex09(Scene):
    def construct(self):
        title(self, "Ex 09  Transpose",
              "reflect across the diagonal: rows become columns")
        M = [[1, 2, 3], [4, 5, 6], [7, 8, 9]]
        grp, rects, texts = make_grid(M, 0.85, 0.7, 28)
        grp.move_to(DOWN * 0.25)
        labA = T("A", 26, GREY_B).next_to(grp, UP, buff=0.2)
        self.play(FadeIn(grp), FadeIn(labA), run_time=0.6)

        # diagonal axis through the middle cells
        c = grp.get_center()
        diag = Line(c + UL * 1.35, c + DR * 1.35, color=ORANGE,
                    stroke_width=2)
        self.play(Create(diag), run_time=0.5)

        # highlight deliberately non-symmetric entries
        hl = SurroundingRectangle(VGroup(rects[0][1], texts[0][1]),
                                  color=YELLOW, buff=0.02, stroke_width=2.5)
        hl2 = SurroundingRectangle(VGroup(rects[1][0], texts[1][0]),
                                   color=YELLOW, buff=0.02, stroke_width=2.5)
        self.play(Create(hl), Create(hl2), run_time=0.35)

        # move every cell to its transposed position (text stays upright)
        moves = []
        cw, ch = 0.85, 0.7
        for i in range(3):
            for j in range(3):
                if i != j:
                    delta = (i - j) * cw * RIGHT + (j - i) * ch * DOWN
                    arc = PI / 2 if i < j else -PI / 2
                    moves.append(rects[i][j].animate(path_arc=arc).shift(delta))
                    moves.append(texts[i][j].animate(path_arc=arc).shift(delta))
        self.play(FadeOut(hl), FadeOut(hl2),
                  LaggedStart(*moves, lag_ratio=0.12), run_time=2.4)
        labT = T("A^T", 26, ORANGE).move_to(labA)
        self.play(FadeOut(labA), FadeIn(labT), run_time=0.4)
        caption(self, "(A^T)[i][j] = A[j][i]     ->     transposition is an involution")


# ------------------------------------------------------------------ ex 10 --
def gj_steps(M):
    """Replay of Matrix::row_echelon(): partial pivoting + Gauss-Jordan.

    Returns the final matrix and the list of elementary operations, with the
    full matrix state after each one -- so the animation shows exactly what
    the implementation does, on real numbers.
    """
    m = [r[:] for r in M]
    R, C = len(m), len(m[0])
    steps, pr = [], 0
    for j in range(C):
        if pr >= R:
            break
        i_max = pr
        for i in range(pr + 1, R):
            if abs(m[i][j]) > abs(m[i_max][j]):
                i_max = i
        steps.append({"op": "argmax", "col": j, "row": pr, "i_max": i_max,
                      "val": m[i_max][j]})
        if abs(m[i_max][j]) < 1e-9:
            steps.append({"op": "skip", "col": j})
            continue
        if i_max != pr:
            m[pr], m[i_max] = m[i_max], m[pr]
            steps.append({"op": "swap", "a": pr, "b": i_max,
                          "mat": copy.deepcopy(m)})
        pv = m[pr][j]
        for k in range(j, C):
            m[pr][k] /= pv
        steps.append({"op": "scale", "row": pr, "by": pv, "col": j,
                      "mat": copy.deepcopy(m)})
        for i in range(R):
            if i != pr:
                f = m[i][j]
                if abs(f) > 1e-9:
                    for k in range(j, C):
                        m[i][k] -= f * m[pr][k]
                    steps.append({"op": "elim", "row": i, "src": pr,
                                  "factor": f, "col": j,
                                  "mat": copy.deepcopy(m)})
        pr += 1
    return m, steps


def fmt(v):
    txt = f"{v:.2f}"
    return "0.00" if txt == "-0.00" else txt


def fmtc(v):
    """Compact form, for the multipliers of L (they are exact here)."""
    return "%g" % round(float(v), 6)


class Ex10(Scene):
    def construct(self):
        title(self, "Ex 10  Row Echelon Form, step by step",
              "the exact path of row_echelon(): partial pivoting, then Gauss-Jordan")

        M = [[1, 2, -1, 2], [2, 1, 1, 7], [-1, 1, 2, 7]]
        final, steps = gj_steps(M)
        R, C = len(M), len(M[0])
        CW, CH = 1.34, 0.72
        MO = LEFT * 3.0 + UP * 0.5

        def pos(i, j):
            return (MO + RIGHT * (j - (C - 1) / 2) * CW
                    + DOWN * (i - (R - 1) / 2) * CH)

        # The cell frames and the numbers are kept as SEPARATE mobjects.
        # A Text that is a child of a group which is in the scene still gets
        # drawn after FadeOut (only the child is dropped from the scene, the
        # parent keeps rendering it), so numbers that are updated repeatedly
        # must not live inside the row groups.
        cells, rects, texts = [], [], []
        for i in range(R):
            crow, rrow, trow = [], [], []
            for j in range(C):
                rect = Rectangle(width=CW * 0.93, height=CH * 0.86,
                                 stroke_width=1.2,
                                 stroke_color=GREY_B).move_to(pos(i, j))
                crow.append(rect)
                rrow.append(rect)
                trow.append(T(fmt(M[i][j]), 24, WHITE, mono=True).move_to(rect))
            cells.append(VGroup(*crow))
            rects.append(rrow)
            texts.append(trow)
        labs = VGroup(*[T(f"R{i}", 20, GREY_B).move_to(
            MO + LEFT * (C * CW / 2 + 0.40) + DOWN * (i - (R - 1) / 2) * CH)
            for i in range(R)])
        cols = VGroup(*[T(f"c{j}", 18, GREY_D).move_to(
            pos(0, j) + UP * (CH / 2 + 0.28)) for j in range(C)])
        numbers = VGroup(*[t for row in texts for t in row])
        self.play(FadeIn(VGroup(*cells, numbers, labs, cols)), run_time=0.8)

        # ---- operation log, on the right
        LOGP = RIGHT * 3.2 + UP * 1.35
        logstep = T("step 0/0", 16, GREY_B).move_to(RIGHT * 3.2 + UP * 1.95)
        logop = T("start", 22, ORANGE).move_to(LOGP)
        lognote = T("elementary row operations", 16, GREY_C).move_to(
            RIGHT * 3.2 + UP * 0.80)
        self.play(FadeIn(VGroup(logstep, logop, lognote)), run_time=0.3)

        def log(k, op, color=ORANGE):
            self.play(
                Transform(logstep, T(f"step {k}/{len(steps)}", 16, GREY_B)
                          .move_to(RIGHT * 3.2 + UP * 1.95)),
                Transform(logop, T(op, 22, color).move_to(LOGP)),
                run_time=0.25)

        def set_row(i, vals, color=WHITE):
            """Replace the numbers of row i (the frames stay put)."""
            old = list(texts[i])
            news = [T(fmt(v), 24, color, mono=True).move_to(pos(i, j))
                    for j, v in enumerate(vals)]
            # cross-fade with a small slide, so the row never goes blank
            # (and the old and new digits are never drawn on top of each
            # other, which would garble them)
            self.play(*[FadeOut(t, shift=UP * 0.42) for t in old],
                      *[FadeIn(n, shift=DOWN * 0.42) for n in news],
                      run_time=0.38)
            texts[i][:] = news

        col_hl = Rectangle(width=CW, height=R * CH + 0.04, fill_color=YELLOW,
                           fill_opacity=0.10, stroke_width=0).move_to(pos(0, 0))
        pivot_box = None
        self.add(col_hl)

        phase, k = None, 0
        for st in steps:
            k += 1
            if st["op"] == "argmax":
                if phase != "pivot":
                    caption(self, "1. choose the pivot: the largest |A[i][j]| "
                                  "in the column (partial pivoting)")
                    phase = "pivot"
                self.play(col_hl.animate.move_to(pos(0, st["col"])),
                          run_time=0.35)
                box = SurroundingRectangle(rects[st["i_max"]][st["col"]],
                                           color=ORANGE, buff=0.015,
                                           stroke_width=2.5)
                log(k, f"max |A[i][c{st['col']}]| = {fmt(st['val'])}   at R{st['i_max']}")
                if pivot_box is None:
                    pivot_box = box
                    self.play(FadeIn(pivot_box), run_time=0.3)
                else:
                    self.play(Transform(pivot_box, box), run_time=0.3)
                self.wait(0.35)
            elif st["op"] == "skip":
                log(k, f"column c{st['col']}: no non-zero pivot -> next column")
                self.wait(0.4)
            elif st["op"] == "swap":
                a, b = st["a"], st["b"]
                log(k, f"swap  R{a} <-> R{b}")
                d = (b - a) * CH
                anims = [cells[a].animate.shift(DOWN * d),
                         cells[b].animate.shift(UP * d)]
                anims += [texts[a][j].animate.shift(DOWN * d) for j in range(C)]
                anims += [texts[b][j].animate.shift(UP * d) for j in range(C)]
                self.play(*anims, run_time=0.65)
                cells[a], cells[b] = cells[b], cells[a]
                rects[a], rects[b] = rects[b], rects[a]
                texts[a], texts[b] = texts[b], texts[a]
                self.wait(0.2)
            elif st["op"] == "scale":
                if phase != "scale":
                    caption(self, "2. normalise the pivot row: R_p /= pivot, "
                                  "so the pivot becomes 1")
                    phase = "scale"
                r = st["row"]
                log(k, f"R{r} /= {fmt(st['by'])}")
                self.play(Indicate(cells[r], color=YELLOW, scale_factor=1.02),
                          run_time=0.35)
                if pivot_box is not None:
                    self.play(Transform(pivot_box, SurroundingRectangle(
                        rects[r][st["col"]], color=ORANGE, buff=0.015,
                        stroke_width=2.5)), run_time=0.25)
                set_row(r, st["mat"][r])
            elif st["op"] == "elim":
                if phase != "elim":
                    caption(self, "3. annihilate the column in every other row: "
                                  "R_i -= A[i][j] x R_p  (Gauss-Jordan)")
                    phase = "elim"
                i, src = st["row"], st["src"]
                log(k, f"R{i} -= ({fmt(st['factor'])}) x R{src}")
                hl_src = SurroundingRectangle(VGroup(cells[src], *texts[src]),
                                              color=TEAL, buff=0.02,
                                              stroke_width=2)
                hl_dst = SurroundingRectangle(VGroup(cells[i], *texts[i]),
                                              color=YELLOW, buff=0.02,
                                              stroke_width=2)
                self.play(Create(hl_src), Create(hl_dst), run_time=0.3)
                set_row(i, st["mat"][i])
                self.play(FadeOut(hl_src), FadeOut(hl_dst), run_time=0.25)

        self.play(FadeOut(col_hl), FadeOut(pivot_box), run_time=0.3)
        piv = VGroup(*[SurroundingRectangle(rects[i][i], color=ORANGE,
                                            buff=0.015, stroke_width=2.5)
                       for i in range(R)])
        self.play(Create(piv), run_time=0.5)
        sol = VGroup(T("[", 44, GREY_A), T("I", 24, WHITE, mono=True),
                     T("|", 24, GREY_A), T("x", 24, ORANGE, mono=True),
                     T("]", 44, GREY_A)).arrange(RIGHT, buff=0.12)
        sol.move_to(RIGHT * 3.2 + DOWN * 0.25)
        self.play(FadeIn(sol), run_time=0.4)
        caption(self, "unique RREF: identity block + the solution column "
                      "x = (1, 2, 3)")
        self.wait(1.2)


# ------------------------------------------------------------------ ex 11 --
class Ex11(Scene):
    def construct(self):
        title(self, "Ex 11  Determinant",
              "how much the linear map scales signed area / volume")

        def unit_plane():
            lines = VGroup()
            for t in [-1, -0.5, 0, 0.5, 1]:
                lines.add(Line([-1, t, 0], [1, t, 0], stroke_width=1,
                               color=GREY_D))
                lines.add(Line([t, -1, 0], [t, 1, 0], stroke_width=1,
                               color=GREY_D))
            sq = Polygon([-1, -1, 0], [1, -1, 0], [1, 1, 0], [-1, 1, 0],
                         stroke_color=YELLOW, stroke_width=3,
                         fill_color=YELLOW, fill_opacity=0.15)
            inner = Polygon([0, 0, 0], [1, 0, 0], [1, 1, 0], [0, 1, 0],
                            stroke_width=0, fill_color=ORANGE,
                            fill_opacity=0.35)
            return VGroup(lines, sq, inner)

        plane = unit_plane().scale(1.5).move_to(LEFT * 1.8 + DOWN * 0.2)
        self.play(FadeIn(plane), run_time=0.7)

        read = VGroup(
            Text("det = ", font=FONT, font_size=30, color=GREY_A),
            Text("1.00", font=MONO, font_size=30, color=ORANGE),
        ).arrange(RIGHT, buff=0.1).to_corner(UR, buff=0.7).shift(DOWN * 1.0)
        self.play(FadeIn(read), run_time=0.4)
        cap = caption(self, "orange square: the true unit area = 1")

        shear = [[1, 0.8], [0, 1]]
        self.play(ApplyMatrix(shear, plane), run_time=1.6)
        caption(self, "shear: det = 1, area unchanged (Cavalieri)", keep=cap)

        scale = [[1.6, 0.4], [0.2, 1.2]]
        newread = VGroup(
            Text("det = ", font=FONT, font_size=30, color=GREY_A),
            Text("1.84", font=MONO, font_size=30, color=ORANGE),
        ).arrange(RIGHT, buff=0.1).move_to(read)
        self.play(ApplyMatrix(scale, plane),
                  Transform(read[1], newread[1]), run_time=1.6)
        caption(self, "det = 1.84  ->  area scaled by 1.84, orientation kept",
                keep=cap)
        self.wait(0.4)
        caption(self, "det 0 = collapsed space;  det < 0 = flipped orientation",
                keep=cap)


# ------------------------------------------------- ex 11, LU reduction -----
def det_steps(M):
    """Replay of the LU reduction behind Matrix<K>::determinant().

    PA = LU with partial pivoting: U keeps the pivots on its diagonal, L holds
    the multipliers (unit lower triangular).  det(A) = (-1)^swaps * prod(U_ii).
    """
    m = [[float(x) for x in row] for row in M]
    n = len(m)
    det, swaps, steps = 1.0, 0, []
    L = [[1.0 if i == j else 0.0 for j in range(n)] for i in range(n)]
    pr = 0
    for j in range(n):
        if pr >= n:
            break
        i_max = max(range(pr, n), key=lambda i: abs(m[i][j]))
        steps.append({"op": "argmax", "col": j, "row": pr, "i_max": i_max,
                      "val": m[i_max][j]})
        if abs(m[i_max][j]) < 1e-9:
            steps.append({"op": "singular", "col": j})
            return 0.0, steps, L
        if i_max != pr:
            m[pr], m[i_max] = m[i_max], m[pr]
            for c in range(pr):           # the multipliers travel with the row
                L[pr][c], L[i_max][c] = L[i_max][c], L[pr][c]
            det *= -1
            swaps += 1
            steps.append({"op": "swap", "a": pr, "b": i_max, "det": det,
                          "mat": copy.deepcopy(m)})
        pv = m[pr][j]
        det *= pv
        steps.append({"op": "pivot", "row": pr, "col": j, "pivot": pv,
                      "det": det, "mat": copy.deepcopy(m)})
        for i in range(pr + 1, n):
            lam = m[i][j] / pv
            if abs(lam) > 1e-12:
                L[i][pr] = lam
                for k in range(j, n):
                    m[i][k] -= lam * m[pr][k]
                steps.append({"op": "elim", "row": i, "src": pr, "lam": lam,
                              "det": det, "mat": copy.deepcopy(m)})
        pr += 1
    return det, steps, L


class Ex11LU(Scene):
    """How LU reduction computes det(A):  det(A) = (-1)^s * prod(pivots)."""

    def construct(self):
        title(self, "Ex 11  Determinant by LU reduction",
              "PA = LU   ->   det(A) = det(P)^-1 · det(L) · det(U) = (-1)^s · prod pivots")

        A = [[0, 2, 3], [1, 1, 1], [2, 4, 1]]      # det = 8
        detA, steps, Lfin = det_steps(A)
        n = len(A)
        CW, CH = 1.05, 0.70
        MO = LEFT * 3.05 + UP * 0.45

        def mpos(i, j):
            return (MO + RIGHT * (j - (n - 1) / 2) * CW
                    + DOWN * (i - (n - 1) / 2) * CH)

        cells, rects, texts = [], [], []
        for i in range(n):
            crow, rrow, trow = [], [], []
            for j in range(n):
                rect = Rectangle(width=CW * 0.92, height=CH * 0.85,
                                 stroke_width=1.2,
                                 stroke_color=GREY_B).move_to(mpos(i, j))
                crow.append(rect)
                rrow.append(rect)
                trow.append(T(fmt(A[i][j]), 24, WHITE, mono=True).move_to(rect))
            cells.append(VGroup(*crow))
            rects.append(rrow)
            texts.append(trow)
        mlab = VGroup(*[T(f"R{i}", 20, GREY_B).move_to(
            MO + LEFT * (n * CW / 2 + 0.35) + DOWN * (i - (n - 1) / 2) * CH)
            for i in range(n)])
        numbers = VGroup(*[t for row in texts for t in row])
        self.play(FadeIn(VGroup(*cells, numbers, mlab)), run_time=0.7)

        # ---- L panel: the multipliers
        LC = 0.72
        LO = RIGHT * 3.05 + DOWN * 0.30

        def lpos(i, j):
            return (LO + RIGHT * (j - (n - 1) / 2) * LC
                    + DOWN * (i - (n - 1) / 2) * (LC * 0.78))

        lrects, lvals = [], []
        for i in range(n):
            rrow, trow = [], []
            for j in range(n):
                r = Rectangle(width=LC * 0.92, height=LC * 0.70,
                              stroke_width=1.0,
                              stroke_color=GREY_C).move_to(lpos(i, j))
                rrow.append(r)
                ch = "1" if i == j else ("0" if j > i else "·")
                col = GREY_A if i == j else (GREY_D if j > i else GREY_B)
                trow.append(T(ch, 18, col, mono=True).move_to(r))
            lrects.append(rrow)
            lvals.append(trow)
        lnote = T("L: the multipliers  (unit lower triangular)", 16, GREY_B)
        lnote.move_to(RIGHT * 3.05 + UP * 0.95)
        lsub = T("det(L) = 1, so L never changes the value", 15, GREY_C)
        lsub.move_to(RIGHT * 3.05 + DOWN * 1.35)
        lsub2 = T("(the implementation also scales each pivot row by 1/pivot", 14,
                  GREY_D).move_to(RIGHT * 3.05 + DOWN * 1.75)
        lsub3 = T(" and multiplies det by the same pivot -- they cancel)", 14,
                  GREY_D).move_to(RIGHT * 3.05 + DOWN * 2.05)
        self.play(FadeIn(VGroup(*[r for row in lrects for r in row],
                                *[t for row in lvals for t in row],
                                lnote, lsub, lsub2, lsub3)), run_time=0.5)

        # ---- determinant accumulator
        dbox = Rectangle(width=3.5, height=0.95, stroke_color=ORANGE,
                         stroke_width=1.6).move_to(RIGHT * 3.05 + UP * 1.95)
        dval = T("det = 1.00", 30, ORANGE, mono=True).move_to(dbox)
        self.play(FadeIn(dbox), FadeIn(dval), run_time=0.4)

        log = T(" ", 20, GREY_A).move_to(RIGHT * 3.05 + DOWN * 2.55)
        self.play(FadeIn(log), run_time=0.2)

        def set_log(txt, color=GREY_A):
            self.play(Transform(log, T(txt, 20, color).move_to(
                RIGHT * 3.05 + DOWN * 2.55)), run_time=0.25)

        def set_det(value, color=ORANGE):
            self.play(Transform(dval, T(f"det = {value}", 30, color, mono=True)
                                .move_to(dbox)), run_time=0.3)

        def fly_det(factor, color):
            tag = T(factor, 24, color, mono=True).move_to(
                MO + RIGHT * 1.75 + DOWN * 1.75)
            self.play(FadeIn(tag, shift=UP * 0.2), run_time=0.25)
            self.play(tag.animate.move_to(dbox.get_center()).scale(0.5),
                      run_time=0.45)
            self.play(FadeOut(tag), run_time=0.15)

        def set_row(i, vals, color=WHITE):
            old = list(texts[i])
            news = [T(fmt(v), 24, color, mono=True).move_to(mpos(i, j))
                    for j, v in enumerate(vals)]
            self.play(*[FadeOut(t, shift=UP * 0.42) for t in old],
                      *[FadeIn(mo, shift=DOWN * 0.42) for mo in news],
                      run_time=0.34)
            texts[i][:] = news

        def set_mul(i, j, val):
            old = lvals[i][j]
            new = T(fmtc(val), 18, TEAL, mono=True).move_to(lpos(i, j))
            self.play(FadeOut(old), FadeIn(new), run_time=0.25)
            lvals[i][j] = new

        col_hl = Rectangle(width=CW, height=n * CH + 0.05, fill_color=YELLOW,
                           fill_opacity=0.10, stroke_width=0).move_to(mpos(0, 0))
        pbox = None
        self.add(col_hl)

        phase = None
        for st in steps:
            if st["op"] == "argmax":
                if phase != "pivot":
                    caption(self, "partial pivoting: the pivot is the largest "
                                  "|A[i][j]| left in the column")
                    phase = "pivot"
                self.play(col_hl.animate.move_to(mpos(0, st["col"])),
                          run_time=0.3)
                set_log(f"column c{st['col']}: max |A[i][j]| = {fmt(st['val'])} "
                        f"at R{st['i_max']}", YELLOW)
                box = SurroundingRectangle(rects[st["i_max"]][st["col"]],
                                           color=ORANGE, buff=0.015,
                                           stroke_width=2.5)
                if pbox is None:
                    pbox = box
                    self.play(FadeIn(pbox), run_time=0.3)
                else:
                    self.play(Transform(pbox, box), run_time=0.3)
                self.wait(0.4)
            elif st["op"] == "swap":
                a, b = st["a"], st["b"]
                if phase != "swap":
                    caption(self, "a row swap flips the sign:  det *= -1")
                    phase = "swap"
                set_log(f"swap R{a} <-> R{b}   ->   det *= -1", RED)
                d = (b - a) * CH
                anims = [cells[a].animate.shift(DOWN * d),
                         cells[b].animate.shift(UP * d)]
                anims += [texts[a][j].animate.shift(DOWN * d) for j in range(n)]
                anims += [texts[b][j].animate.shift(UP * d) for j in range(n)]
                for c in range(a):        # accumulated multipliers move too
                    anims.append(lvals[a][c].animate.shift(
                        DOWN * (b - a) * LC * 0.78))
                    anims.append(lvals[b][c].animate.shift(
                        UP * (b - a) * LC * 0.78))
                self.play(*anims, run_time=0.6)
                cells[a], cells[b] = cells[b], cells[a]
                rects[a], rects[b] = rects[b], rects[a]
                texts[a], texts[b] = texts[b], texts[a]
                for c in range(a):
                    lvals[a][c], lvals[b][c] = lvals[b][c], lvals[a][c]
                fly_det("x (-1)", RED)
                set_det(fmt(st["det"]), RED)
                self.wait(0.3)
            elif st["op"] == "pivot":
                if phase != "det":
                    caption(self, "the pivot multiplies the determinant:  "
                                  "det *= pivot")
                    phase = "det"
                set_log(f"pivot = {fmt(st['pivot'])}   ->   det *= "
                        f"{fmt(st['pivot'])}", ORANGE)
                fly_det(f"x {fmt(st['pivot'])}", ORANGE)
                set_det(fmt(st["det"]), ORANGE)
                self.wait(0.25)
            elif st["op"] == "elim":
                if phase != "elim":
                    caption(self, "eliminate below the pivot: R_i -= λ·R_p  --  "
                                  "a shear, so det is unchanged")
                    phase = "elim"
                i, src, lam = st["row"], st["src"], st["lam"]
                set_log(f"R{i} -= λ·R{src}   with   λ = {fmt(lam)}", TEAL)
                tag = T(f"λ = {fmt(lam)}", 22, TEAL, mono=True).move_to(
                    mpos(i, n - 1) + RIGHT * 1.9)
                self.play(FadeIn(tag, shift=LEFT * 0.2), run_time=0.3)
                hl = SurroundingRectangle(VGroup(cells[src], *texts[src]),
                                          color=TEAL, buff=0.02, stroke_width=2)
                self.play(Create(hl), run_time=0.25)
                set_row(i, st["mat"][i])
                self.play(FadeOut(hl), run_time=0.2)
                self.play(tag.animate.move_to(lpos(i, src)).scale(0.8),
                          run_time=0.45)
                self.play(FadeOut(tag), run_time=0.15)
                set_mul(i, src, lam)
                self.wait(0.25)
            elif st["op"] == "singular":
                set_log("no pivot left  ->  singular, det = 0", RED)
                self.wait(0.8)

        # ---- wrap up
        self.play(FadeOut(col_hl), FadeOut(pbox), run_time=0.3)
        diag = VGroup(*[SurroundingRectangle(rects[i][i], color=ORANGE,
                                             buff=0.015, stroke_width=2.5)
                        for i in range(n)])
        self.play(Create(diag), run_time=0.5)
        caption(self, "U is upper triangular: det(U) = product of the pivots")
        self.wait(0.7)
        # the cells of L that were never filled hold a zero
        for i in range(n):
            for j in range(i):
                if abs(Lfin[i][j]) < 1e-12:
                    old = lvals[i][j]
                    new = T("0", 18, GREY_D, mono=True).move_to(lpos(i, j))
                    self.play(FadeOut(old), FadeIn(new), run_time=0.12)
                    lvals[i][j] = new
        res = VGroup(
            T("det(A) = (-1)^2 · 2.00 · 2.00 · 2.00 = ", 24, WHITE),
            T(fmt(detA), 30, ORANGE, mono=True)).arrange(RIGHT, buff=0.2)
        res.move_to(RIGHT * 3.05 + DOWN * 3.0)
        self.play(FadeIn(res), run_time=0.5)
        caption(self, "P·A = L·U, and det(L) = 1, so only the pivots matter")
        self.wait(1.0)


# ------------------------------------------------------------------ ex 12 --
class Ex12(Scene):
    def construct(self):
        title(self, "Ex 12  Inverse",
              "Gauss-Jordan on [A | I]  ->  A^-1")
        A = [[1.5, 0.5], [0.2, 1.2]]
        Ai = np.linalg.inv(np.array(A)).tolist()

        lines = VGroup()
        for t in [-1, -0.5, 0, 0.5, 1]:
            lines.add(Line([-1, t, 0], [1, t, 0], stroke_width=1, color=GREY_D))
            lines.add(Line([t, -1, 0], [t, 1, 0], stroke_width=1, color=GREY_D))
        sq = Polygon([-1, -1, 0], [1, -1, 0], [1, 1, 0], [-1, 1, 0],
                     stroke_color=YELLOW, stroke_width=3,
                     fill_color=YELLOW, fill_opacity=0.12)
        corner = Dot([1, -1, 0], color=RED, radius=0.09)
        plane = VGroup(lines, sq, corner).scale(1.5).move_to(DOWN * 0.3)
        self.play(FadeIn(plane), run_time=0.7)

        mA = T("A", 24, ORANGE).to_corner(UL, buff=0.8).shift(DOWN * 1.1)
        self.play(FadeIn(mA), run_time=0.3)
        cap = caption(self, "apply A  (det = 1.7, invertible)")
        self.play(ApplyMatrix(A, plane), run_time=1.6)
        self.wait(0.3)
        mA2 = T("A^-1", 24, ORANGE).move_to(mA)
        self.play(Transform(mA, mA2), run_time=0.3)
        caption(self, "now apply A^-1: every point comes home", keep=cap)
        self.play(ApplyMatrix(Ai, plane), run_time=1.8)
        self.play(Indicate(corner, color=RED, scale_factor=1.8), run_time=0.6)
        caption(self, "A^-1 A = I    <->    det A != 0", keep=cap)


# ------------------------------------------------------------------ ex 13 --
class Ex13(Scene):
    def construct(self):
        title(self, "Ex 13  Rank",
              "dimension of the image  =  number of pivots")

        def plane():
            lines = VGroup()
            for t in [-1, -0.5, 0, 0.5, 1]:
                lines.add(Line([-1, t, 0], [1, t, 0], stroke_width=1,
                               color=GREY_D))
                lines.add(Line([t, -1, 0], [t, 1, 0], stroke_width=1,
                               color=GREY_D))
            sq = Polygon([-1, -1, 0], [1, -1, 0], [1, 1, 0], [-1, 1, 0],
                         stroke_color=YELLOW, stroke_width=2.5,
                         fill_color=YELLOW, fill_opacity=0.10)
            return VGroup(lines, sq).scale(0.95).move_to(LEFT * 2.4 + DOWN * 0.4)

        p = plane()
        self.play(FadeIn(p), run_time=0.6)
        cap = caption(self, "full rank 2: the plane stays a plane")
        self.play(ApplyMatrix([[1, 0.6], [0.4, 1.4]], p), run_time=1.5)
        lab = T("rank = 2", 30, ORANGE).to_corner(UR, buff=0.8).shift(DOWN * 1.0)
        self.play(FadeIn(lab), run_time=0.4)
        self.wait(0.5)

        self.play(FadeOut(p), FadeOut(lab), run_time=0.4)
        p2 = plane()
        self.play(FadeIn(p2), run_time=0.4)
        cap = caption(self, "rank 1 matrix: every column lands on one line",
                      keep=cap)
        self.play(ApplyMatrix([[1, 2], [0.5, 1]], p2), run_time=2.0)
        lab2 = T("rank = 1", 30, ORANGE).to_corner(UR, buff=0.8).shift(DOWN * 1.0)
        self.play(FadeIn(lab2), run_time=0.4)
        caption(self, "rank + nullity = n     (1 + 1 = 2 here)", keep=cap)


# ------------------------------------------------------------------ ex 14 --
class Ex14(Scene):
    def construct(self):
        title(self, "Ex 14  Perspective Projection",
              "the frustum is squeezed into the cube [-1, 1]^3")

        # depth z -> right, height -> up.  eye at origin, screen at z = 1
        O = LEFT * 4.0 + DOWN * 2.0
        depth = 1.5    # world units per z
        height = 2.2   # world units per metre

        def P(z, y):
            return O + RIGHT * (z * depth) + UP * (y * height)

        axis = Line(P(0, 0), P(4.6, 0), stroke_width=1.5, color=GREY_D)
        screen = DashedLine(P(1, -0.6), P(1, 1.7), color=BLUE_B,
                            stroke_width=2)
        eye = Dot(P(0, 0), radius=0.09, color=WHITE)
        lab_eye = T("eye", 20, GREY_B).next_to(eye, DOWN, buff=0.15)
        lab_scr = T("screen  (z = 1)", 18, BLUE_B).next_to(screen, UP, buff=0.1)
        self.play(FadeIn(VGroup(axis, eye, lab_eye)), run_time=0.5)
        self.play(Create(screen), FadeIn(lab_scr), run_time=0.4)

        cap = caption(self, "three objects of identical height, at z = 2, 3, 4")
        objs = []
        for z in (2.0, 3.0, 4.0):
            bar = Line(P(z, 0), P(z, 1.5), color=YELLOW, stroke_width=6)
            capbar = Line(P(z, 1.5) + LEFT * 0.1, P(z, 1.5) + RIGHT * 0.1,
                          color=YELLOW, stroke_width=4)
            objs += [bar, capbar]
        self.play(*[Create(o) for o in objs], run_time=0.8)

        rays = VGroup()
        dots = VGroup()
        for z in (2.0, 3.0, 4.0):
            rays.add(DashedLine(P(0, 0), P(z, 1.5), color=GREY_B,
                                stroke_width=1.5))
            dots.add(Dot(P(1, 1.5 / z), color=ORANGE, radius=0.07))
        self.play(Create(rays), run_time=0.8)
        caption(self, "each ray crosses the screen at height y / z", keep=cap)
        self.play(FadeIn(dots), run_time=0.5)
        labz = T("y / z", 20, ORANGE).next_to(dots[0], RIGHT, buff=0.18)
        self.play(FadeIn(labz), run_time=0.3)
        caption(self, "w = z, so the pipeline divides by w:  further = smaller",
                keep=cap)
        self.wait(0.6)


# ------------------------------------------------------------------ ex 15 --
class Ex15(Scene):
    def construct(self):
        title(self, "Ex 15  Complex Vector Spaces",
              "multiplying by z rotates and scales -- the field is closed")
        O = LEFT * 2.8 + DOWN * 0.5
        self.add(Line(O + LEFT * 3.0, O + RIGHT * 4.0, stroke_width=1.2,
                      color=GREY_D))
        self.add(Line(O + DOWN * 2.3, O + UP * 2.3, stroke_width=1.2,
                      color=GREY_D))
        self.play(FadeIn(Circle(radius=1.45, color=GREY_B, stroke_width=1.2)
                         .move_to(O)), run_time=0.5)

        r, phi = 1.25, 36 * DEGREES
        R = 1.45
        pts = [np.array([R * r ** k * np.cos(k * phi),
                         R * r ** k * np.sin(k * phi), 0]) for k in range(5)]
        start = O + pts[0]
        arrow = Arrow(O, start, buff=0, color=YELLOW, stroke_width=6,
                      max_tip_length_to_length_ratio=0.14)
        lz = T("1 + 0i", 22, YELLOW).next_to(start, RIGHT, buff=0.12)
        self.play(GrowArrow(arrow), FadeIn(lz), run_time=0.7)
        caption(self, "start at 1, multiply by z = 1.25 (cos 36 + i sin 36)")

        ghosts = VGroup()
        for k in range(1, 5):
            new = Arrow(O, O + pts[k], buff=0, color=ORANGE, stroke_width=5,
                        max_tip_length_to_length_ratio=0.14)
            ghost = Dot(O + pts[k], radius=0.06, color=ORANGE)
            arcs = Arc(radius=R * r ** (k - 0.5), start_angle=(k - 0.5) * phi - 0.25,
                       angle=0.5, arc_center=O, color=GREY_B, stroke_width=1)
            self.play(Transform(arrow, new), FadeIn(ghost), Create(arcs),
                      run_time=0.55)
            ghosts.add(ghost, arcs)
            if k == 2:
                pass
        lz2 = T("z^4", 24, ORANGE)
        lz2.next_to(O + pts[4], DL, buff=0.15)
        self.play(FadeIn(lz2), run_time=0.4)
        caption(self, "|a+bi| = sqrt(a^2 + b^2);  division multiplies by the conjugate")