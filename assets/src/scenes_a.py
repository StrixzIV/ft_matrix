"""Manim scenes for the 42 `matrix` project -- exercises 00 to 07.

Each scene is a short (~6-9 s) animation illustrating the linear algebra
behind one exercise.  Rendered to GIF by render.sh.
"""

from manim import *
import numpy as np

FONT = "DejaVu Sans"
MONO = "DejaVu Sans Mono"


# ---------------------------------------------------------------- helpers ---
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


def cross_axes(origin, half_w=5.6, half_h=2.5):
    return VGroup(
        Line(origin + LEFT * half_w, origin + RIGHT * half_w,
             stroke_width=1.5, color=GREY_D),
        Line(origin + DOWN * half_h, origin + UP * half_h,
             stroke_width=1.5, color=GREY_D),
    )


def vec(origin, v, color, width=6):
    return Arrow(origin, origin + np.array(v) * np.array([1, 1, 0]), buff=0,
                 stroke_width=width, color=color,
                 max_tip_length_to_length_ratio=0.16,
                 max_stroke_width_to_length_ratio=16)


def grid(mat, cell_w=0.78, cell_h=0.60, fs=26, color=WHITE):
    rows, cols = len(mat), len(mat[0])
    cells = []
    for i in range(rows):
        row = []
        for j in range(cols):
            r = Rectangle(width=cell_w, height=cell_h, stroke_width=1.4,
                          stroke_color=GREY_B)
            r.move_to(RIGHT * (j - (cols - 1) / 2) * cell_w
                      + DOWN * (i - (rows - 1) / 2) * cell_h)
            t = T(mat[i][j], fs, color, mono=True).move_to(r)
            row.append(VGroup(r, t))
        cells.append(row)
    grp = VGroup(*[c for row in cells for c in row])
    return grp, cells


# ------------------------------------------------------------------ ex 00 --
class Ex00(Scene):
    def construct(self):
        title(self, "Ex 00  Vector Space Operations",
              "addition  ·  subtraction  ·  scalar scaling")
        O = LEFT * 3.4 + DOWN * 1.0
        u = np.array([2.4, 0.9, 0.0])
        v = np.array([0.8, 2.3, 0.0])
        self.add(cross_axes(O))

        au = vec(O, u, YELLOW)
        lu = T("u", 26, YELLOW).next_to(O + u, RIGHT, buff=0.10)
        av = vec(O, v, TEAL)
        lv = T("v", 26, TEAL).next_to(O + v, UP, buff=0.10)
        self.play(GrowArrow(au), FadeIn(lu), run_time=0.8)
        self.play(GrowArrow(av), FadeIn(lv), run_time=0.8)

        par = Polygon(O, O + u, O + u + v, O + v, stroke_color=GREY_B,
                      stroke_width=1.4, fill_color=BLUE_D, fill_opacity=0.12)
        vcopy = vec(O + u, v, TEAL, 4).set_opacity(0.85)
        res = vec(O, u + v, ORANGE)
        lr = T("u + v", 26, ORANGE).next_to(O + u + v, RIGHT, buff=0.10)
        self.play(FadeIn(par), GrowArrow(vcopy), run_time=0.7)
        self.play(GrowArrow(res), FadeIn(lr), run_time=0.8)
        cap = caption(self, "Commutativity:   u + v  =  v + u")
        self.wait(0.7)

        # scalar action
        self.play(FadeOut(VGroup(par, vcopy, av, lv, lr, cap)),
                  FadeOut(au), FadeOut(lu), run_time=0.5)
        u2 = vec(O, 2.0 * u, YELLOW)
        l2 = T("2u", 26, YELLOW).next_to(O + 2.0 * u, RIGHT, buff=0.10)
        self.play(GrowArrow(u2), FadeIn(l2), run_time=0.9)
        u3 = vec(O, -0.8 * u, RED)
        l3 = T("-0.8u", 26, RED).next_to(O - 0.8 * u, LEFT, buff=0.10)
        self.play(GrowArrow(u3), FadeIn(l3), run_time=0.9)
        caption(self, "Scalar action:   alpha in K     (alpha u stretches / flips)")


# ------------------------------------------------------------------ ex 01 --
class Ex01(Scene):
    def construct(self):
        title(self, "Ex 01  Linear Combination",
              "x = a v1 + b v2   sweeps the span")
        O = LEFT * 3.0 + DOWN * 0.9
        v1 = np.array([1.9, 0.7, 0.0])
        v2 = np.array([0.6, 1.9, 0.0])
        self.add(cross_axes(O))

        f1 = vec(O, v1, YELLOW, 3).set_opacity(0.55)
        f2 = vec(O, v2, TEAL, 3).set_opacity(0.55)
        l1 = T("v1", 22, YELLOW).next_to(O + v1, DR, buff=0.06)
        l2 = T("v2", 22, TEAL).next_to(O + v2, UL, buff=0.06)
        self.play(FadeIn(VGroup(f1, f2, l1, l2)), run_time=0.7)

        a = ValueTracker(0.8)
        b = ValueTracker(0.5)
        a1 = always_redraw(lambda: vec(O, a.get_value() * v1, YELLOW, 4))
        a2 = always_redraw(lambda: vec(O + a.get_value() * v1,
                                       b.get_value() * v2, TEAL, 4))
        ares = always_redraw(lambda: vec(O, a.get_value() * v1
                                         + b.get_value() * v2, ORANGE, 6))
        dot = always_redraw(lambda: Dot(O + a.get_value() * v1
                                        + b.get_value() * v2, radius=0.07,
                                        color=ORANGE))
        trail = TracedPath(dot.get_center, stroke_color=ORANGE, stroke_width=2.5)
        self.add(a1, a2, ares, trail, dot)
        cap = caption(self, "x = a v1 + b v2      (a, b in K)")
        self.play(a.animate.set_value(1.45), b.animate.set_value(1.1),
                  run_time=2.0)
        self.play(a.animate.set_value(0.45), b.animate.set_value(0.15),
                  run_time=2.0)
        span = Polygon(LEFT * 5.4 + DOWN * 2.4, RIGHT * 5.4 + DOWN * 2.4,
                       RIGHT * 5.4 + UP * 2.3, LEFT * 5.4 + UP * 2.3,
                       fill_color=BLUE_E, fill_opacity=0.10, stroke_width=0)
        self.play(FadeIn(span), FadeOut(cap), run_time=0.5)
        caption(self, "Every linear combination lies in  span(v1, v2) = R^2")


# ------------------------------------------------------------------ ex 02 --
class Ex02(Scene):
    def construct(self):
        title(self, "Ex 02  Linear Interpolation (lerp)",
              "affine combination with coefficients summing to 1")
        Pu = np.array([-3.1, -1.0, 0.0])
        Pv = np.array([3.0, 1.3, 0.0])
        seg = DashedLine(Pu, Pv, color=GREY_B, stroke_width=2)
        du = Dot(Pu, color=YELLOW, radius=0.09)
        dv = Dot(Pv, color=TEAL, radius=0.09)
        lu = T("u  (t = 0)", 22, YELLOW).next_to(Pu, DOWN, buff=0.15)
        lv = T("v  (t = 1)", 22, TEAL).next_to(Pv, UP, buff=0.15)
        self.play(FadeIn(VGroup(seg, du, dv, lu, lv)), run_time=0.7)

        t = ValueTracker(0.0)
        p = always_redraw(lambda: Dot(Pu + t.get_value() * (Pv - Pu),
                                      color=ORANGE, radius=0.11))
        ghost = always_redraw(lambda: Line(Pu, Pu + t.get_value() * (Pv - Pu),
                                          color=ORANGE, stroke_width=3))
        readout = always_redraw(lambda: VGroup(
            Text("t = ", font=FONT, font_size=28, color=GREY_A),
            Text(f"{t.get_value():.2f}", font=MONO, font_size=28,
                 color=ORANGE),
        ).arrange(RIGHT, buff=0.08).to_corner(UR, buff=0.6).shift(DOWN * 0.9))
        self.add(ghost, p, readout)
        cap = caption(self, "lerp(u, v, t) = (1 - t)u + tv     is on the segment")
        self.play(t.animate.set_value(1.0), run_time=2.6, rate_func=smooth)
        self.play(t.animate.set_value(0.35), run_time=1.6, rate_func=smooth)
        caption(self, "(1 - t) + t = 1   ->   affine, frame independent", keep=cap)


# ------------------------------------------------------------------ ex 03 --
class Ex03(Scene):
    def construct(self):
        title(self, "Ex 03  Dot Product",
              "u . v = |u| |v| cos(theta)")
        O = LEFT * 2.4 + DOWN * 1.4
        u = np.array([3.2, 1.0, 0.0])
        v = np.array([1.4, 2.6, 0.0])
        p = (u @ v) / (v @ v) * v
        self.add(cross_axes(O, 5.0, 2.3))

        au = vec(O, u, YELLOW)
        lu = T("u", 26, YELLOW).next_to(O + u, RIGHT, buff=0.10)
        av = vec(O, v, TEAL)
        lv = T("v", 26, TEAL).next_to(O + v, UR, buff=0.06)
        self.play(GrowArrow(au), GrowArrow(av), FadeIn(VGroup(lu, lv)),
                  run_time=1.0)

        proj = Line(O, O + p, color=GREEN, stroke_width=8)
        drop = DashedLine(O + u, O + p, color=GREEN_A, stroke_width=2)
        # right-angle marker at p
        vhat = v / np.linalg.norm(v)
        perp = np.array([-vhat[1], vhat[0], 0.0])
        s = 0.22
        ra = Polygon(O + p, O + p - s * vhat, O + p - s * vhat + s * perp,
                     O + p + s * perp, stroke_width=1.5, color=GREEN_A)
        self.play(Create(proj), Create(drop), run_time=0.9)
        self.play(Create(ra), run_time=0.4)
        lproj = T("proj_v u", 22, GREEN).move_to(O + RIGHT * 1.7 + DOWN * 1.25)
        self.play(FadeIn(lproj), run_time=0.4)
        caption(self, "u . v = |u| |v| cos(theta)   ->   signed projection length")
        self.wait(0.9)


# ------------------------------------------------------------------ ex 04 --
class Ex04(Scene):
    """The same vector under L1, L2 and L-infinity.

    The outline drawn in each panel is the sphere of that norm *through the
    tip of the arrow* (|x| = ||v||_norm), so the arrow ends exactly on the
    outline -- diamond, circle or square.
    """

    def construct(self):
        title(self, "Ex 04  Vector Norms",
              "one vector, three ways of measuring its length")

        v = np.array([0.95, 0.65, 0.0])
        S = 1.05                        # world units per coordinate unit
        n1 = abs(v[0]) + abs(v[1])      # 1.60
        n2 = float(np.hypot(v[0], v[1]))  # 1.15
        ninf = max(abs(v[0]), abs(v[1]))  # 0.95
        tip = v * S

        xs = [-4.6, 0.0, 4.6]
        names = ["L1  taxicab", "L2  euclidean", "L-inf  chebyshev"]
        cols = [YELLOW, ORANGE, TEAL]
        centers = [RIGHT * x + UP * 0.15 for x in xs]

        for cx, nm, col in zip(centers, names, cols):
            self.add(Line(cx + LEFT * 2.1, cx + RIGHT * 2.1, stroke_width=1,
                          color=GREY_D))
            self.add(Line(cx + DOWN * 2.1, cx + UP * 2.1, stroke_width=1,
                          color=GREY_D))
            self.add(T(nm, 22, GREY_A).move_to(cx + UP * 2.55))

        cap = caption(self, "v = (0.95, 0.65)   -- the outline passes exactly "
                            "through the tip of the arrow")

        # ---------------------------------------------------------- L1 -----
        O1 = centers[0]
        r1 = n1 * S
        dia = Polygon(O1 + RIGHT * r1, O1 + UP * r1, O1 + LEFT * r1,
                      O1 + DOWN * r1, stroke_color=YELLOW_E, stroke_width=1.6,
                      fill_color=YELLOW_E, fill_opacity=0.05)
        self.play(Create(dia), run_time=1.0)
        self.wait(0.3)
        leg1 = Arrow(O1, O1 + RIGHT * v[0] * S, buff=0, color=cols[0],
                     stroke_width=5, max_tip_length_to_length_ratio=0.4)
        self.play(GrowArrow(leg1), run_time=0.9)
        leg2 = Arrow(O1 + RIGHT * v[0] * S, O1 + tip, buff=0, color=cols[0],
                     stroke_width=5, max_tip_length_to_length_ratio=0.4)
        self.play(GrowArrow(leg2), run_time=0.7)
        self.play(FadeIn(Dot(O1 + tip, radius=0.07, color=WHITE)), run_time=0.3)
        l1 = T("|v|_1 = |x| + |y| = 1.60", 20, cols[0]).move_to(O1 + DOWN * 2.35)
        self.play(FadeIn(l1), run_time=0.5)
        self.wait(1.2)

        # ---------------------------------------------------------- L2 -----
        O2 = centers[1]
        r2 = n2 * S
        cir = Circle(radius=r2, stroke_color=ORANGE, stroke_width=1.6,
                     fill_color=ORANGE, fill_opacity=0.06).move_to(O2)
        self.play(Create(cir), run_time=1.0)
        self.wait(0.3)
        drop = DashedLine(O2 + tip, O2 + RIGHT * v[0] * S, color=GREY_B,
                          stroke_width=2)
        run = DashedLine(O2, O2 + RIGHT * v[0] * S, color=GREY_B,
                         stroke_width=2)
        self.play(Create(run), Create(drop), run_time=0.6)
        a2 = Arrow(O2, O2 + tip, buff=0, color=cols[1], stroke_width=5,
                   max_tip_length_to_length_ratio=0.14)
        self.play(GrowArrow(a2), run_time=0.9)
        self.play(FadeIn(Dot(O2 + tip, radius=0.07, color=WHITE)), run_time=0.3)
        l2 = T("|v|_2 = sqrt(x^2 + y^2) = 1.15", 20, cols[1]).move_to(
            O2 + DOWN * 2.35)
        self.play(FadeIn(l2), run_time=0.5)
        self.wait(1.2)

        # ------------------------------------------------------- L-inf -----
        O3 = centers[2]
        r3 = ninf * S
        sq = Square(side_length=2 * r3, stroke_color=TEAL, stroke_width=1.6,
                    fill_color=TEAL, fill_opacity=0.06).move_to(O3)
        self.play(Create(sq), run_time=1.0)
        self.wait(0.3)
        a3 = Arrow(O3, O3 + tip, buff=0, color=cols[2], stroke_width=5,
                   max_tip_length_to_length_ratio=0.14)
        self.play(GrowArrow(a3), run_time=0.9)
        widest = Line(O3, O3 + RIGHT * r3, color=WHITE, stroke_width=3)
        self.play(Create(widest), run_time=0.5)
        self.play(FadeIn(Dot(O3 + tip, radius=0.07, color=WHITE)), run_time=0.3)
        l3 = T("|v|_inf = max(|x|, |y|) = 0.95", 20, cols[2]).move_to(
            O3 + DOWN * 2.35)
        self.play(FadeIn(l3), run_time=0.5)
        self.wait(1.0)

        caption(self, "the sphere of each norm through the same point: "
                      "diamond, circle, square", keep=cap)
        self.wait(1.2)


# ------------------------------------------------------------------ ex 05 --
class Ex05(Scene):
    def construct(self):
        title(self, "Ex 05  Cosine Similarity",
              "the cosine of the angle between two vectors")
        O = LEFT * 3.4 + DOWN * 0.9
        ux = np.array([3.0, 0.0, 0.0])
        self.add(cross_axes(O, 5.4, 2.3))
        au = vec(O, ux, YELLOW)
        lu = T("u", 26, YELLOW).next_to(O + ux, RIGHT, buff=0.1)
        self.play(GrowArrow(au), FadeIn(lu), run_time=0.7)

        th = ValueTracker(0.18)
        R = 2.7
        av = always_redraw(lambda: vec(
            O, np.array([R * np.cos(th.get_value()), R * np.sin(th.get_value()), 0]),
            TEAL))
        arc = always_redraw(lambda: Arc(
            radius=0.85, start_angle=0, angle=max(th.get_value(), 0.001),
            arc_center=O, color=ORANGE, stroke_width=4))
        lth = always_redraw(lambda: T("theta", 22, ORANGE).move_to(
            O + 1.25 * np.array([np.cos(th.get_value() / 2),
                                 np.sin(th.get_value() / 2), 0]) + UP * 0.45))
        read = always_redraw(lambda: VGroup(
            Text("cos theta = ", font=FONT, font_size=30, color=GREY_A),
            Text(f"{np.cos(th.get_value()):.2f}", font=MONO, font_size=30,
                 color=ORANGE),
        ).arrange(RIGHT, buff=0.1).to_corner(UR, buff=0.6).shift(DOWN * 0.9))
        self.add(av, arc, lth, read)
        cap = caption(self, "cos theta = (u . v) / (|u| |v|)")
        self.play(th.animate.set_value(1.45), run_time=1.8)
        self.play(th.animate.set_value(2.95), run_time=1.8)
        caption(self, "1 = same direction    0 = orthogonal    -1 = opposite",
                keep=cap)


# ------------------------------------------------------------------ ex 06 --
class Ex06(ThreeDScene):
    def construct(self):
        self.set_camera_orientation(phi=72 * DEGREES, theta=-58 * DEGREES,
                                    zoom=1.28)
        def axis_line(a, b):
            return Line(np.array(a), np.array(b), stroke_color=GREY_B,
                        stroke_width=2)

        axes = VGroup(axis_line((-2.2, 0, 0), (2.2, 0, 0)),
                      axis_line((0, -2.2, 0), (0, 2.2, 0)),
                      axis_line((0, 0, -2.2), (0, 0, 2.2)))

        u = np.array([1.8, 0, 0])
        v = np.array([0.6, 1.4, 0])
        au = Arrow3D(start=ORIGIN, end=u, color=YELLOW, thickness=0.035)
        av = Arrow3D(start=ORIGIN, end=v, color=TEAL, thickness=0.035)
        par = Polygon(ORIGIN, u, u + v, v, stroke_color=GREY_B,
                      stroke_width=1.2, fill_color=YELLOW_E, fill_opacity=0.22)

        self.play(Create(axes), run_time=0.6)
        self.play(Create(au), Create(av), FadeIn(par), run_time=1.0)

        lu = T("u", 24, YELLOW).move_to(u + RIGHT * 0.30 + DOWN * 0.32)
        lv = T("v", 24, TEAL).move_to(v + UP * 0.25)
        self.add_fixed_orientation_mobjects(lu, lv)
        self.play(FadeIn(lu), FadeIn(lv), run_time=0.3)

        cap = T("the parallelogram spanned by u and v", 20, GREY_A)
        cap.to_edge(DOWN, buff=0.25)
        self.add_fixed_in_frame_mobjects(cap)
        self.play(FadeIn(cap), run_time=0.4)

        cross = np.array([0.0, 0.0, u[0] * v[1]])
        ac = Arrow3D(start=ORIGIN, end=cross, color=ORANGE, thickness=0.045)
        lc = T("u x v", 24, ORANGE).move_to(cross + RIGHT * 0.35 + UP * 0.18)
        self.add_fixed_orientation_mobjects(lc)
        self.play(Create(ac), FadeIn(lc), run_time=1.0)

        cap2 = T("|u x v| = area,  and  u x v is orthogonal to both", 20, GREY_A)
        cap2.to_edge(DOWN, buff=0.25)
        self.add_fixed_in_frame_mobjects(cap2)
        self.play(FadeOut(cap), FadeIn(cap2), run_time=0.45)
        self.move_camera(phi=64 * DEGREES, theta=-22 * DEGREES, run_time=2.2)
        self.wait(0.3)


# ------------------------------------------------------------------ ex 07 --
class Ex07(Scene):
    def construct(self):
        title(self, "Ex 07  Matrix Multiplication",
              "C[i][j] = sum_k  A[i][k] * B[k][j]")

        A = [[1, 2], [3, 4]]
        B = [[5, 6], [7, 8]]
        C = [[19, 22], [43, 50]]

        ga, ca = grid(A)
        gb, cb = grid(B)
        gc, cc = grid([["?", "?"], ["?", "?"]], color=ORANGE)
        ga.move_to(LEFT * 4.2 + DOWN * 0.2)
        gb.move_to(LEFT * 0.9 + DOWN * 0.2)
        gc.move_to(RIGHT * 2.6 + DOWN * 0.2)
        mul = T("x", 34, GREY_A).move_to(LEFT * 2.55 + DOWN * 0.2)
        eq = T("=", 34, GREY_A).move_to(RIGHT * 0.85 + DOWN * 0.2)
        lblA = T("A", 22, GREY_B).next_to(ga, UP, buff=0.12)
        lblB = T("B", 22, GREY_B).next_to(gb, UP, buff=0.12)
        lblC = T("A x B", 22, ORANGE).next_to(gc, UP, buff=0.12)
        self.play(FadeIn(VGroup(ga, gb, gc, mul, eq, lblA, lblB, lblC)),
                  run_time=0.7)

        cap = caption(self, "one entry of the product is a dot product")
        dots = {(0, 0): "1.5 + 2.7 = 19", (0, 1): "1.6 + 2.8 = 22",
                (1, 0): "3.5 + 4.7 = 43", (1, 1): "3.6 + 4.8 = 50"}
        for (i, j), expr in dots.items():
            hlA = SurroundingRectangle(VGroup(*ca[i]), color=YELLOW, buff=0.03,
                                       stroke_width=2)
            hlB = SurroundingRectangle(VGroup(*[cb[k][j] for k in range(2)]),
                                       color=TEAL, buff=0.03, stroke_width=2)
            newt = T(C[i][j], 26, ORANGE, mono=True).move_to(cc[i][j][1])
            newcap = T(f"C[{i+1}][{j+1}] = {expr}", 21, GREY_A).to_edge(
                DOWN, buff=0.25)
            self.play(Create(hlA), Create(hlB), run_time=0.28)
            self.play(Transform(cc[i][j][1], newt), FadeOut(cap), FadeIn(newcap),
                      run_time=0.35)
            cap = newcap
            self.play(FadeOut(hlA), FadeOut(hlB), run_time=0.15)
        caption(self, "i, k, j loop order keeps B and C contiguous in memory",
                keep=cap)