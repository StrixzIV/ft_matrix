# High-Performance Generic Linear Algebra Library (C++20)

A high-performance, header-only, generic linear algebra library implemented from scratch in C++20. Designed to operate across arbitrary scalar fields $K$ (including single-precision floats, doubles, and complex numbers $\mathbb{C}$), the library leverages hardware-accelerated SIMD intrinsics (AVX2 / ARM NEON), fused multiply-add (`std::fma`), cache-conscious matrix multiplication, and numerically stable algorithms with partial pivoting.

---

## Table of Contents

- [Architectural Constraints & Design Principles](#architectural-constraints--design-principles)
- [Project Directory Structure](#project-directory-structure)
- [Compilation & Testing](#compilation--testing)
- [Animated Companion for the Evaluator](#animated-companion-for-the-evaluator)
- [Mathematical Concepts & "Where Code Meets Theorem"](#mathematical-concepts--where-code-meets-theorem)
  - [Ex 00: Addition, Subtraction, and Scaling](#ex-00-addition-subtraction-and-scaling)
  - [Ex 01: Linear Combination](#ex-01-linear-combination)
  - [Ex 02: Linear Interpolation (lerp)](#ex-02-linear-interpolation-lerp)
  - [Ex 03: Dot Product](#ex-03-dot-product)
  - [Ex 04: Vector Norms (L1, L2, L∞)](#ex-04-vector-norms-l1-l2-l)
  - [Ex 05: Cosine Similarity](#ex-05-cosine-similarity)
  - [Ex 06: Cross Product](#ex-06-cross-product)
  - [Ex 07: Matrix Multiplication](#ex-07-matrix-multiplication)
  - [Ex 08: Trace](#ex-08-trace)
  - [Ex 09: Transpose](#ex-09-transpose)
  - [Ex 10: Reduced Row-Echelon Form (RREF)](#ex-10-reduced-row-echelon-form-rref)
  - [Ex 11: Determinant](#ex-11-determinant)
  - [Ex 12: Matrix Inverse](#ex-12-matrix-inverse)
  - [Ex 13: Rank](#ex-13-rank)
  - [Ex 14: Perspective Projection Matrix (Bonus)](#ex-14-perspective-projection-matrix-bonus)
  - [Ex 15: Complex Vector Spaces (Bonus)](#ex-15-complex-vector-spaces-bonus)
- [Summary Complexity & Constraints Matrix](#summary-complexity--constraints-matrix)

---

## Architectural Constraints & Design Principles

The library is engineered strictly against the rules outlined in `.agents/rules/project-guideline.md`:

1. **C++20 Concepts for Generic Fields:**
   The scalar field $K$ is constrained via `ScalarType` (`include/Vector.hpp`), enforcing algebraic field requirements at compile-time (closure under $+$, $-$, $*$, $/$, additive identity $0$, multiplicative identity $1$, and total ordering for pivoting).
2. **Zero Math Library Dependencies:**
   No standard math library (`<cmath>`) is used for core vector/matrix arithmetic. Only hardware/compiler primitives explicitly permitted by specific exercises are utilized:
   - `std::fma` (fused multiply-add)
   - `std::pow` (for $L^2$ Euclidean norm)
   - `std::max` / `safe_abs` (for $L^\infty$ norm and partial pivoting)
   - `std::tan` (strictly for perspective projection)
3. **Compile-Time SIMD Dispatching:**
   Operations on 32-bit floats (`K = float`) are accelerated using 256-bit AVX2 (`_mm256_*`) or 128-bit ARM NEON (`v*q_f32`) intrinsics via `if constexpr (std::is_same_v<K, float>)`. Any custom or non-float type (such as `Complex`) seamlessly falls back to scalar loops without runtime overhead.
4. **Memory Layout & Cache Locality:**
   Matrices are stored as flat 1D continuous vectors (`std::vector<K> data`) with 2D coordinate indexing: $(r, c) \mapsto r \times \text{cols} + c$. In matrix multiplication, loop orders are rearranged to $(i, k, j)$ to maximize CPU cache line re-use and vectorization.
5. **Accumulating Paradigm with Operator Overloading:**
   In accordance with the specification, all primary mutating operations are accumulating methods (e.g., `u.add(v)`, `u.sub(v)`, `u.scl(k)`). Natural mathematical operators (`+`, `-`, `*`, `==`, `!=`) wrap these mutating methods cleanly.

---

## Project Directory Structure

```
matrix/
├── include/
│   ├── Vector.hpp        # Vector class declaration & C++20 ScalarType concept
│   ├── Vector.tpp        # Vector template implementation
│   ├── Matrix.hpp        # Matrix class declaration
│   ├── Matrix.tpp        # Matrix template implementation
│   ├── Complex.hpp       # Complex number struct declaration
│   ├── Complex.tpp       # Complex arithmetic implementation
│   ├── SIMD.hpp          # AVX2 and ARM NEON hardware acceleration wrappers
│   ├── MathUtils.hpp     # Branchless/safe absolute value utilities
│   └── Epsilon.hpp       # Epsilon traits for floating-point comparisons
├── tests/
│   ├── test_ex00.cpp     # Tests for Vector/Matrix add, sub, scale
│   ├── test_ex01.cpp     # Tests for Linear Combination
│   ├── test_ex02.cpp     # Tests for Linear Interpolation (lerp)
│   ├── test_ex03.cpp     # Tests for Dot Product
│   ├── test_ex04.cpp     # Tests for L1, L2, Linf Vector Norms
│   ├── test_ex05.cpp     # Tests for Cosine Similarity
│   ├── test_ex06.cpp     # Tests for 3D Cross Product
│   ├── test_ex07.cpp     # Tests for Matrix Multiplication
│   ├── test_ex08.cpp     # Tests for Matrix Trace
│   ├── test_ex09.cpp     # Tests for Matrix Transposition
│   ├── test_ex10.cpp     # Tests for Reduced Row-Echelon Form (RREF)
│   ├── test_ex11.cpp     # Tests for Matrix Determinant
│   ├── test_ex12.cpp     # Tests for Matrix Inversion
│   ├── test_ex13.cpp     # Tests for Matrix Rank
│   ├── test_ex14.cpp     # Tests for Perspective Projection Matrix
│   └── test_ex15.cpp     # Tests for Complex Vector Spaces
├── Makefile
├── assets/
│   ├── ex00-*.gif ... ex15-*.gif   # one short animation per exercise (see below)
│   └── src/                        # Manim scene sources + render.sh that produced them
└── README.md
```

---

## Compilation & Testing

The build system utilizes `c++` with flags `-std=c++20 -Wall -Wextra -Werror -O3 -march=native`.

```bash
# Compile all test executables (ex00 through ex15)
make all

# Run all test suites
make test_all

# Compile and run a specific exercise
make ex00
./ex00

# Clean build artifacts
make fclean
```

---

## Animated Companion for the Evaluator

Every exercise below has a short animation (7–16 s, no sound) that shows the linear algebra behind the code geometrically — Ex 11 has two, one on the geometry of the determinant and one on the LU reduction that computes it. They live in [`assets/`](assets/) and are embedded in their respective sections; this table is the map.

| Ex | Animation | What to look for |
| :--- | :--- | :--- |
| 00 | [`assets/ex00-vector-operations.gif`](assets/ex00-vector-operations.gif) | Parallelogram rule for `u + v = v + u`; `alpha u` stretching and flipping. |
| 01 | [`assets/ex01-linear-combination.gif`](assets/ex01-linear-combination.gif) | The point `a·v1 + b·v2` sweeping out the span as `a` and `b` vary. |
| 02 | [`assets/ex02-lerp.gif`](assets/ex02-lerp.gif) | A point sliding along the segment, with `t` and the coefficients summing to 1. |
| 03 | [`assets/ex03-dot-product.gif`](assets/ex03-dot-product.gif) | Orthogonal drop from `u` onto `v`; the dot product as a signed projection. |
| 04 | [`assets/ex04-norms.gif`](assets/ex04-norms.gif) | The same vector measured three ways; the outline drawn in each panel is that norm's sphere **through the tip of the arrow** (diamond for `L1`, circle for `L2`, square for `L∞`), so the tip lands exactly on it. |
| 05 | [`assets/ex05-cosine-similarity.gif`](assets/ex05-cosine-similarity.gif) | `cos θ` tracked live from `+1` (same direction) to `-1` (opposite). |
| 06 | [`assets/ex06-cross-product.gif`](assets/ex06-cross-product.gif) | `u × v` rising perpendicular to the plane of `u`, `v`; its length equals the parallelogram's area. |
| 07 | [`assets/ex07-matrix-multiplication.gif`](assets/ex07-matrix-multiplication.gif) | A row of `A` and a column of `B` highlighted to produce one entry of `A × B`. |
| 08 | [`assets/ex08-trace.gif`](assets/ex08-trace.gif) | `tr(AB)` and `tr(BA)` both summing to 69 — the cyclic invariance. |
| 09 | [`assets/ex09-transpose.gif`](assets/ex09-transpose.gif) | Cells migrating across the diagonal: `(A^T)[i][j] = A[j][i]`. |
| 10 | [`assets/ex10-rref.gif`](assets/ex10-rref.gif) | Step-by-step Gauss-Jordan on a 3x4 system: pivot selection, row swap, normalisation and elimination above/below -- all 13 real operations, ending at `[ I \| x ]`. |
| 11 | [`assets/ex11-determinant.gif`](assets/ex11-determinant.gif) | A shear preserving area (Cavalieri), then a map scaling it by `det = 1.84`. |
| 11·LU | [`assets/ex11-lu-reduction.gif`](assets/ex11-lu-reduction.gif) | The LU reduction behind `determinant()`: partial pivoting, `det *= -1` per swap, `det *= pivot`, elimination free of charge — ending at det = 8.00, with the multipliers collected into `L`. |
| 12 | [`assets/ex12-inverse.gif`](assets/ex12-inverse.gif) | `A` distorts the grid, `A⁻¹` restores it: `A⁻¹A = I`. |
| 13 | [`assets/ex13-rank.gif`](assets/ex13-rank.gif) | Full rank keeps a plane; a rank-1 map collapses it onto a line (`rank + nullity = n`). |
| 14 | [`assets/ex14-projection.gif`](assets/ex14-projection.gif) | Identical objects shrinking with depth because the pipeline divides by `w = z`. |
| 15 | [`assets/ex15-complex.gif`](assets/ex15-complex.gif) | Multiplying by `z = 1.25·e^{i36°}` repeatedly: rotation plus scaling on the complex plane. |

The scenes are plain [Manim Community](https://www.manim.community/) scenes written against `manim 0.22`; the GIFs are encoded with `ffmpeg` at 720 px, 12 fps, **played 1.5× slower than the raw render** so every label can be read at a comfortable pace. They are reproducible from source:

```bash
cd assets/src
./render.sh scenes_a.py Ex00 Ex01 Ex02 Ex03 Ex04 Ex05 Ex06 Ex07   # exercises 00-07
./render.sh scenes_b.py Ex08 Ex09 Ex10 Ex11 Ex11LU Ex12 Ex13 Ex14 Ex15   # exercises 08-15
./make_gifs.sh                                                    # mp4 -> slowed GIF
```

`render.sh` only pins a writable `TMPDIR`/media directory and calls `manim`; no TeX installation is required (all labels are rendered with system fonts via Pango). Set `SLOWDOWN=2` or `FPS=15` for `make_gifs.sh` to re-tune the pace.

---

## Mathematical Concepts & "Where Code Meets Theorem"

### Ex 00: Addition, Subtraction, and Scaling

![Ex 00 — animated illustration](assets/ex00-vector-operations.gif)

*Vector addition as a parallelogram, then scalar scaling (stretch and flip).*

#### 1. Mathematical Theory
* **Vector Space Axioms:** A vector space $(V, +, \cdot)$ over a field $K$ forms an **Abelian group** under addition $(V, +)$:
  - Commutativity: $u + v = v + u$
  - Associativity: $(u + v) + w = u + (v + w)$
  - Additive identity and inverse: $u + \mathbf{0} = u$ and $u - v = u + (-v)$
* **Scalar Multiplication Action:** Scaling is a monoid action $\cdot : K \times V \to V$ satisfying:
  - $\alpha(\beta v) = (\alpha\beta)v$ and $1 \cdot v = v$
  - Distributivity: $\alpha(u + v) = \alpha u + \alpha v$ and $(\alpha + \beta)u = \alpha u + \beta u$
* The exact same axioms apply component-wise to the matrix ring $\mathcal{M}_{m, n}(K)$.

#### 2. Where Code Meets Theorem
* **Code Reference:** `include/Vector.tpp:40-129`, `include/Matrix.tpp:88-160`.
* **Hardware Vectorization:** Because vector addition and scaling are embarrassingly parallel across components ($u_i \leftarrow u_i + v_i$), `include/SIMD.hpp` routes float buffers to 256-bit AVX2 registers (`_mm256_add_ps`, `_mm256_sub_ps`, `_mm256_mul_ps`) or ARM NEON registers (`vaddq_f32`, `vmulq_f32`), processing 8 (or 4) floats per CPU cycle.
* **Complexity:** Time $O(n)$, Auxiliary Space $O(1)$ in-place ($O(n)$ if returning a copy).

---

### Ex 01: Linear Combination

![Ex 01 — animated illustration](assets/ex01-linear-combination.gif)

*A linear combination $a\,v_1 + b\,v_2$ sweeping the span as the coefficients change.*

#### 1. Mathematical Theory
* **Linear Span:** Given a sequence of vectors $\{v_1, v_2, \dots, v_p\} \subset K^n$ and scalars $\{\alpha_1, \alpha_2, \dots, \alpha_p\} \subset K$, their linear combination is:
  $$\mathbf{x} = \sum_{j=1}^p \alpha_j \mathbf{v}_j$$
* The set of all possible linear combinations defines the subspace $\operatorname{span}(v_1, \dots, v_p)$.

#### 2. Where Code Meets Theorem
* **Code Reference:** `include/Vector.tpp:254-275` (`linear_combination`).
* **Fused Multiply-Add Hardware Execution:** Computing $\sum_j \alpha_j v_{j, i}$ via naive $a \cdot b + c$ introduces two successive rounding errors per term. Using `std::fma(vectors[j][i], scalars[j], result[i])`:
  - The intermediate product is calculated to infinite precision before rounding once upon addition.
  - Mitigates numerical drift while compiling down to hardware FMA instructions (e.g., `vfmadd231ps`).
* **Complexity:** Time $O(p \cdot n)$, Auxiliary Space $O(n)$.

---

### Ex 02: Linear Interpolation (`lerp`)

![Ex 02 — animated illustration](assets/ex02-lerp.gif)

*A point sliding from $u$ to $v$: the affine combination $(1-t)u + tv$.*

#### 1. Mathematical Theory
* **Affine and Convex Combinations:** An affine space lacks an intrinsic origin, but affine combinations $\sum \lambda_i p_i$ where $\sum \lambda_i = 1$ are independent of coordinate frames.
* For two points/vectors $u, v$, the affine line segment parametrized by $t \in [0, 1]$ is:
  $$\operatorname{lerp}(u, v, t) = (1 - t)u + tv = u + t(v - u)$$
  When $t \in [0, 1]$, this is a **convex combination**.

#### 2. Where Code Meets Theorem
* **Code Reference:** `include/Vector.tpp:284-309` (`lerp`).
* **Monotonicity & Boundary Guarantee:** Factoring into $u + t(v - u)$ and computing via `std::fma(t, v - u, u)` guarantees that at $t = 0$, the function returns $u$ exactly, eliminating rounding error from $(1 - t)$ when $t \to 0$.
* **Complexity:** Time $O(n)$, Auxiliary Space $O(n)$.

---

### Ex 03: Dot Product

![Ex 03 — animated illustration](assets/ex03-dot-product.gif)

*The dot product as the signed length of the projection of $u$ onto $v$.*

#### 1. Mathematical Theory
* **Inner Product Space $(V, \langle \cdot, \cdot \rangle)$:** The Euclidean dot product is a symmetric, positive-definite bilinear form:
  $$\langle u, v \rangle = u \cdot v = \sum_{i=1}^n u_i v_i$$
  Satisfying:
  1. Linearity: $\langle \alpha u + \beta v, w \rangle = \alpha \langle u, w \rangle + \beta \langle v, w \rangle$
  2. Symmetry: $\langle u, v \rangle = \langle v, u \rangle$ (for real vector spaces)
  3. Positive-definiteness: $\langle u, u \rangle \ge 0$, and $\langle u, u \rangle = 0 \iff u = \mathbf{0}$

#### 2. Where Code Meets Theorem
* **Code Reference:** `include/Vector.tpp:137-158` (`Vector<K>::dot`) & `include/Vector.tpp:412-415` (`operator*`).
* **Accumulation via FMA:** The reduction loop accumulates products into the scalar accumulator using `res = std::fma(data[i], v.data[i], res)`.
* **Complexity:** Time $O(n)$, Auxiliary Space $O(1)$.

---

### Ex 04: Vector Norms ($L^1$, $L^2$, $L^\infty$)

![Ex 04 — animated illustration](assets/ex04-norms.gif)

*One vector measured with three norms. Each panel draws the sphere of that norm through the tip of the arrow — `‖v‖₁ = 1.60`, `‖v‖₂ = 1.15`, `‖v‖∞ = 0.95` — so the same arrow ends on a diamond, a circle or a square.*

#### 1. Mathematical Theory
* **Normed Vector Space $(V, \|\cdot\|)$:** A norm maps vectors to non-negative real numbers satisfying:
  1. Positive-definiteness: $\|v\| \ge 0$, and $\|v\| = 0 \iff v = \mathbf{0}$
  2. Absolute homogeneity: $\|\alpha v\| = |\alpha| \|v\|$
  3. Triangle Inequality (Minkowski): $\|u + v\| \le \|u\| + \|v\|$
* **The Three Fundamental Metrics:**
  - **$L^1$ Norm (Taxicab / Manhattan):** $\|v\|_1 = \sum_{i=1}^n |v_i|$
  - **$L^2$ Norm (Euclidean):** Induced by the inner product $\|v\|_2 = \sqrt{\langle v, v \rangle} = \left(\sum_{i=1}^n v_i^2\right)^{1/2}$
  - **$L^\infty$ Norm (Chebyshev / Maximum):** $\|v\|_\infty = \max_{1 \le i \le n} |v_i| = \lim_{p \to \infty} \left(\sum_{i=1}^n |v_i|^p\right)^{1/p}$

#### 2. Where Code Meets Theorem
* **Code Reference:** `include/Vector.tpp:164-205` (`norm_1`, `norm`, `norm_inf`).
* **Strict Function Adherence:** Because `std::sqrt` is forbidden by the subject constraints, `norm()` computes Euclidean length via `std::pow(res, 0.5f)`. `norm_inf()` uses a running supremum loop with `safe_abs`.
* **Complexity:** Time $O(n)$, Auxiliary Space $O(1)$.

---

### Ex 05: Cosine Similarity

![Ex 05 — animated illustration](assets/ex05-cosine-similarity.gif)

*The cosine of the angle as one vector rotates from $0^\circ$ to $180^\circ$.*

#### 1. Mathematical Theory
* **The Cauchy-Schwarz Inequality:**
  $$|\langle u, v \rangle| \le \|u\|_2 \cdot \|v\|_2$$
* Because $\left|\frac{\langle u, v \rangle}{\|u\|_2 \|v\|_2}\right| \le 1$ for any non-zero vectors in an inner product space, there exists a unique geometric angle $\theta \in [0, \pi]$ defined by:
  $$\cos \theta = \frac{u \cdot v}{\|u\|_2 \|v\|_2}$$

#### 2. Where Code Meets Theorem
* **Code Reference:** `include/Vector.tpp:318-324` (`angle_cos`).
* **Pure Algebraic Derivation:** Trigonometric functions like `std::cos` are entirely bypassed. The cosine is calculated directly from previous primitives: `u.dot(v) / (u.norm() * v.norm())`.
* **Complexity:** Time $O(n)$, Auxiliary Space $O(1)$.

---

### Ex 06: Cross Product

![Ex 06 — animated illustration](assets/ex06-cross-product.gif)

*The cross product: orthogonal to both $u$ and $v$, with length equal to the parallelogram's area.*

#### 1. Mathematical Theory
* **Exterior Algebra & Hodge Dual:** In $\mathbb{R}^3$, the cross product $u \times v = \star(u \wedge v)$ maps two vectors to a unique vector orthogonal to the plane spanned by $u$ and $v$.
* **Geometric & Algebraic Properties:**
  - Orthogonality: $(u \times v) \cdot u = (u \times v) \cdot v = 0$
  - Magnitude: $\|u \times v\|_2 = \|u\|_2 \|v\|_2 \sin \theta$ (area of the spanned parallelogram)
  - Formal Determinant:
    $$u \times v = \det \begin{pmatrix} \mathbf{i} & \mathbf{j} & \mathbf{k} \\ u_0 & u_1 & u_2 \\ v_0 & v_1 & v_2 \end{pmatrix} = \begin{pmatrix} u_1 v_2 - u_2 v_1 \\ u_2 v_0 - u_0 v_2 \\ u_0 v_1 - u_1 v_0 \end{pmatrix}$$

#### 2. Where Code Meets Theorem
* **Code Reference:** `include/Vector.tpp:332-340` (`cross_product`).
* **Dimensional Constraint:** Enforces $\dim(u) = \dim(v) = 3$ (throwing `std::invalid_argument` if violated), evaluating the $2 \times 2$ minor determinants directly.
* **Complexity:** $O(1)$ time and auxiliary space.

---

### Ex 07: Matrix Multiplication

![Ex 07 — animated illustration](assets/ex07-matrix-multiplication.gif)

*Every entry of $A \times B$ is a row $\cdot$ column dot product.*

#### 1. Mathematical Theory
* **Composition of Linear Transformations:** Let $T: K^p \to K^m$ and $S: K^n \to K^p$ have matrix representations $A \in \mathcal{M}_{m, p}(K)$ and $B \in \mathcal{M}_{p, n}(K)$. The composite transformation $(T \circ S): K^n \to K^m$ corresponds to matrix multiplication:
  $$(AB)_{i, j} = \sum_{k=1}^p A_{i, k} B_{k, j}$$
* **Matrix-Vector Product:** $A v = \sum_{j=1}^p v_j A_{*, j}$ is the linear combination of the column vectors of $A$.

#### 2. Where Code Meets Theorem
* **Code Reference:** `include/Matrix.tpp:169-234` (`mul_vec`, `mul_mat`) and `operator*`.
* **Hardware-Optimized Loop Order ($i, k, j$):**
  Standard naive matrix multiplication uses $(i, j, k)$ loops, which strides across columns of $B$, causing continuous CPU cache misses. In `Matrix<K>::mul_mat`:
  ```cpp
  for (std::size_t i = 0; i < rows; ++i) {
      for (std::size_t k = 0; k < cols; ++k) {
          K r = (*this)(i, k);
          for (std::size_t j = 0; j < m.cols; ++j) {
              res(i, j) = std::fma(r, m(k, j), res(i, j));
          }
      }
  }
  ```
  By moving loop $j$ to the innermost level, both $B(k, j)$ and $C(i, j)$ are accessed sequentially along continuous memory addresses (stride 1). This enables CPU spatial cache line re-use and automatic SIMD vectorization.
* **Complexity:** Matrix-Vector: Time $O(m \cdot n)$. Matrix-Matrix: Time $O(m \cdot n \cdot p)$.

---

### Ex 08: Trace

![Ex 08 — animated illustration](assets/ex08-trace.gif)

*The diagonal sum is invariant under the cyclic swap $AB \leftrightarrow BA$.*

#### 1. Mathematical Theory
* **Spectral Invariant:** The trace $\operatorname{tr}: \mathcal{M}_n(K) \to K$ sums the diagonal entries:
  $$\operatorname{tr}(A) = \sum_{i=1}^n A_{i, i}$$
* **Cyclic Property & Similarity Invariance:**
  $$\operatorname{tr}(AB) = \operatorname{tr}(BA) \implies \operatorname{tr}(P A P^{-1}) = \operatorname{tr}(A)$$
  This establishes that the trace is an intrinsic coordinate-free property of the underlying linear operator, equal to the sum of its eigenvalues counted with algebraic multiplicity: $\operatorname{tr}(A) = \sum_i \lambda_i$.

#### 2. Where Code Meets Theorem
* **Code Reference:** `include/Matrix.tpp:242-255` (`Matrix<K>::trace`).
* Validates `is_square()`, then extracts diagonal entries with index offset $i \cdot (n + 1)$ in a single $O(n)$ pass.
* **Complexity:** Time $O(n)$, Auxiliary Space $O(1)$.

---

### Ex 09: Transpose

![Ex 09 — animated illustration](assets/ex09-transpose.gif)

*Transposition as a reflection across the main diagonal: rows become columns.*

#### 1. Mathematical Theory
* **Dual Spaces & Adjoint Operator:** For a linear transformation $T: V \to W$, the dual map $T^*: W^* \to V^*$ operates on linear functionals $g \in W^*$ via $(T^*(g))(v) = g(T(v))$.
* In finite dimensions with dual bases, the matrix representation of $T^*$ is the transpose $A^T \in \mathcal{M}_{n, m}(K)$:
  $$(A^T)_{i, j} = A_{j, i}$$

#### 2. Where Code Meets Theorem
* **Code Reference:** `include/Matrix.tpp:262-273` (`Matrix<K>::transpose`).
* Maps flat 1D indices from $(r \cdot \text{cols} + c)$ to $(c \cdot \text{rows} + r)$ into a new matrix of swapped dimensions $(\text{cols}, \text{rows})$.
* **Complexity:** Time $O(m \cdot n)$, Space $O(m \cdot n)$.

---

### Ex 10: Reduced Row-Echelon Form (RREF)

![Ex 10 — animated illustration](assets/ex10-rref.gif)

*Gauss-Jordan elimination: pivots are normalised, then entries above and below are annihilated.*

#### 0. The Algorithm, Step by Step

The animation above is a frame-accurate replay of `Matrix<K>::row_echelon()` (`include/Matrix.tpp:281-317`) on the augmented system

```text
R0[ 1,  2, -1 |  2]
R1[ 2,  1,  1 |  7]        (solution:  x = (1, 2, 3))
R2[-1,  1,  2 |  7]
```

Every elementary row operation the implementation performs is shown, in order:

| # | Elementary operation | State of the matrix |
| :--- | :--- | :--- |
| 1 | pivot column `c0`: largest absolute value = **2.00** at `R1` (partial pivoting) | `unchanged` |
| 2 | **swap** `R0 <-> R1` | `R0[2.00, 1.00, 1.00, 7.00] R1[1.00, 2.00, -1.00, 2.00] R2[-1.00, 1.00, 2.00, 7.00]` |
| 3 | **normalise** `R0 /= 2.00` | `R0[1.00, 0.50, 0.50, 3.50] R1[1.00, 2.00, -1.00, 2.00] R2[-1.00, 1.00, 2.00, 7.00]` |
| 4 | **eliminate** `R1 -= (1.00) x R0` | `R0[1.00, 0.50, 0.50, 3.50] R1[0.00, 1.50, -1.50, -1.50] R2[-1.00, 1.00, 2.00, 7.00]` |
| 5 | **eliminate** `R2 -= (-1.00) x R0` | `R0[1.00, 0.50, 0.50, 3.50] R1[0.00, 1.50, -1.50, -1.50] R2[0.00, 1.50, 2.50, 10.50]` |
| 6 | pivot column `c1`: largest absolute value = **1.50** at `R1` (partial pivoting) | `unchanged` |
| 7 | **normalise** `R1 /= 1.50` | `R0[1.00, 0.50, 0.50, 3.50] R1[0.00, 1.00, -1.00, -1.00] R2[0.00, 1.50, 2.50, 10.50]` |
| 8 | **eliminate** `R0 -= (0.50) x R1` | `R0[1.00, 0.00, 1.00, 4.00] R1[0.00, 1.00, -1.00, -1.00] R2[0.00, 1.50, 2.50, 10.50]` |
| 9 | **eliminate** `R2 -= (1.50) x R1` | `R0[1.00, 0.00, 1.00, 4.00] R1[0.00, 1.00, -1.00, -1.00] R2[0.00, 0.00, 4.00, 12.00]` |
| 10 | pivot column `c2`: largest absolute value = **4.00** at `R2` (partial pivoting) | `unchanged` |
| 11 | **normalise** `R2 /= 4.00` | `R0[1.00, 0.00, 1.00, 4.00] R1[0.00, 1.00, -1.00, -1.00] R2[0.00, 0.00, 1.00, 3.00]` |
| 12 | **eliminate** `R0 -= (1.00) x R2` | `R0[1.00, 0.00, 0.00, 1.00] R1[0.00, 1.00, -1.00, -1.00] R2[0.00, 0.00, 1.00, 3.00]` |
| 13 | **eliminate** `R1 -= (-1.00) x R2` | `R0[1.00, 0.00, 0.00, 1.00] R1[0.00, 1.00, 0.00, 2.00] R2[0.00, 0.00, 1.00, 3.00]` |

Final form -- pivots boxed, identity block on the left, solution in the last column:

```text
R0[1.00, 0.00, 0.00, 1.00]
R1[0.00, 1.00, 0.00, 2.00]
R2[0.00, 0.00, 1.00, 3.00]      ->   x = (1, 2, 3)
```

Three properties the implementation guarantees are visible in the trace: the pivot is always the **largest** remaining entry in its column (step 1 swaps `R0` and `R1`, so no elimination multiplier exceeds 1 in magnitude), each pivot row is **normalised** so its pivot becomes 1, and the pivot column is annihilated **above and below** (Gauss-Jordan), not only below as in plain forward elimination.

#### 1. Mathematical Theory & Elementary Row Operations
Every elementary row operation applied to an $m \times n$ matrix $A$ is mathematically equivalent to **pre-multiplying** $A$ by an invertible $m \times m$ **elementary matrix** $E$:
$$A' = E \cdot A$$

There are three fundamental types of elementary row operations:
1. **Row Swap ($R_i \leftrightarrow R_j$):** Pre-multiplication by a **permutation matrix** $P_{ij}$ (an identity matrix with rows $i$ and $j$ interchanged). Its inverse is itself ($P_{ij}^{-1} = P_{ij}$), and $\det(P_{ij}) = -1$.
2. **Row Scaling ($R_i \leftarrow \alpha R_i, \alpha \neq 0$):** Pre-multiplication by a diagonal scaling matrix $D_i(\alpha)$ where entry $(i, i) = \alpha$. Invertible with $\det(D_i(\alpha)) = \alpha$.
3. **Row Shear / Elimination ($R_i \leftarrow R_i - \lambda R_j$):** Pre-multiplication by a lower or upper triangular **Frobenius shear matrix** $M_{ij}(-\lambda)$ having $-\lambda$ at position $(i, j)$ and $1$ on the diagonal. Invertible with $\det(M_{ij}(-\lambda)) = 1$.

**Subspace Invariants:**
Because every elementary matrix $E$ is invertible, Gaussian elimination preserves fundamental algebraic properties:
- $\operatorname{row}(E A) = \operatorname{row}(A)$ (the row space is invariant)
- $\ker(E A) = \ker(A)$ (the kernel / null space is invariant)

**Canonical Uniqueness Theorem:**
While standard Row-Echelon Form (REF) is not unique, every matrix has a **strictly unique Reduced Row-Echelon Form (RREF)**, independent of the exact sequence of elementary operations applied:
1. All non-zero rows lie above all-zero rows.
2. The leading entry (pivot) of every non-zero row is $1$ and appears strictly to the right of the pivot in the row above.
3. Every pivot is the **sole non-zero entry** in its column (annihilated both above and below).

#### 2. Where Code Meets Theorem: Pivot Selection & Annihilation
* **Code Reference:** `include/Matrix.tpp:281-317` (`Matrix<K>::row_echelon`).

```
   Original Matrix                  REF (Forward Only)                 RREF (Full Annihilation)
[  2   1  -1   8 ]               [ [1]  0.5 -0.5   4 ]              [ [1]   0    0    2 ]
[ -3  -1   2 -11 ]    ----->     [  0  [1]   1     2 ]   ----->     [  0   [1]   0    3 ]
[ -2   1   2  -3 ]               [  0   0   [1]  -1 ]              [  0    0   [1]  -1 ]
                              (Zeroes ONLY below pivot)          (Zeroes ABOVE and BELOW pivot)
```

* **The Numerical Necessity of Partial Pivoting:**
  In pure mathematics, any non-zero element can serve as a pivot. However, in finite-precision floating-point arithmetic (IEEE-754), choosing an arbitrarily small pivot $\varepsilon \approx 10^{-16}$ causes the elimination multiplier $\lambda = \frac{A_{i, j}}{\varepsilon} \approx 10^{16}$ to explode, leading to catastrophic floating-point cancellation and massive error growth.
  In lines 285-290, the code performs **partial pivoting**:
  ```cpp
  std::size_t i_max = pivot_row;
  for (std::size_t i = pivot_row + 1; i < res.rows; ++i) {
      if (safe_abs(static_cast<float>(res(i, j))) > safe_abs(static_cast<float>(res(i_max, j)))) {
          i_max = i;
      }
  }
  if (safe_abs(static_cast<float>(res(i_max, j))) < 1e-9) continue;
  ```
  By selecting $i_{\max} = \arg\max_{i \ge \text{pivot\_row}} |A_{i, j}|$, the multiplier satisfies:
  $$|\lambda| = \left|\frac{A_{i, j}}{A_{\text{pivot}, j}}\right| \le 1$$
  This bounds floating-point error propagation and guarantees backward numerical stability.

* **Pivot Normalization:**
  After swapping rows, the pivot row is scaled so the pivot becomes $1$:
  $$R_{\text{pivot\_row}} \leftarrow \frac{1}{A_{\text{pivot\_row}, j}} \cdot R_{\text{pivot\_row}}$$
  In lines 297-300:
  ```cpp
  K pivot_val = res(pivot_row, j);
  for (std::size_t k = j; k < res.cols; ++k) {
      res(pivot_row, k) /= pivot_val;
  }
  ```

* **Bidirectional Column Annihilation (Gauss-Jordan):**
  Unlike REF which only zeroes entries below the pivot ($i > \text{pivot\_row}$), RREF executes full Gauss-Jordan elimination across all other rows ($i \neq \text{pivot\_row}$), annihilating entries both above and below in lines 302-314:
  ```cpp
  for (std::size_t i = 0; i < res.rows; ++i) {
      if (i != pivot_row) {
          K factor = res(i, j);
          for (std::size_t k = j; k < res.cols; ++k) {
              if constexpr (std::is_floating_point_v<K>) {
                  res(i, k) = std::fma(-factor, res(pivot_row, k), res(i, k));
              } else {
                  res(i, k) -= factor * res(pivot_row, k);
              }
          }
      }
  }
  ```
  Executing $A_{i, k} \leftarrow (-\text{factor}) \cdot A_{\text{pivot}, k} + A_{i, k}$ via `std::fma` ensures single-rounding hardware evaluation, avoiding compound rounding drift.
* **Complexity:** Time $O(n^3)$, Auxiliary Space $O(n^2)$.

---

### Ex 11: Determinant

![Ex 11 — animated illustration](assets/ex11-determinant.gif)

*The determinant as an area scaling factor; a shear leaves the area untouched.*

#### 0. The Reduction, Step by Step

![Ex 11 — LU reduction](assets/ex11-lu-reduction.gif)

*The reduction traced operation by operation on `A = [[0, 2, 3], [1, 1, 1], [2, 4, 1]]` — a matrix that forces two row swaps. The accumulator starts at `det = 1.00` and ends at `8.00`.*

| # | Elementary operation | Effect on `det` |
| :--- | :--- | :--- |
| 1 | find the pivot: largest `abs(A[i][c0])` = **2.00** at `R2` | *no change* |
| 2 | **swap** `R0 <-> R2` — a transposition | `det *= -1  ->  -1.00` |
| 3 | **use the pivot** `U[1][1] = 2.00` | `det *= 2.00  ->  -2.00` |
| 4 | **eliminate** `R1 -= (0.5) x R0`  ->  `L[2][1] = 0.5` | *unchanged (shear)* |
| 5 | find the pivot: largest `abs(A[i][c1])` = **2.00** at `R2` | *no change* |
| 6 | **swap** `R1 <-> R2` — a transposition | `det *= -1  ->  2.00` |
| 7 | **use the pivot** `U[2][2] = 2.00` | `det *= 2.00  ->  4.00` |
| 8 | **eliminate** `R2 -= (-0.5) x R1`  ->  `L[3][2] = -0.5` | *unchanged (shear)* |
| 9 | find the pivot: largest `abs(A[i][c2])` = **2.00** at `R2` | *no change* |
| 10 | **use the pivot** `U[3][3] = 2.00` | `det *= 2.00  ->  8.00` |

The three operations are the whole story:

- **Elimination (step 4, 8) costs nothing:** `R_i -= lambda R_p` is a shear, Cava­lieri's principle, `det = 1` contribution.
- **A swap flips the sign** (steps 2, 6): the permutation matrix has `det = -1`, so the accumulator picks up `(-1)^s` with `s` the number of transpositions.
- **The pivots multiply in** (steps 3, 7, 10): `U` is triangular, so its determinant is the product of its diagonal, and `det(L) = 1` because `L` has a unit diagonal.

The same matrix factored, with both factors verified exactly:

```text
L = [[1, 0, 0], [0, 1, 0], [0.5, -0.5, 1]]     unit lower triangular, det(L) = 1
U = [[2, 4, 1], [0, 2, 3], [0, 0, 2]]          upper triangular, det(U) = 2·2·2 = 8

P·A = L·U            det(A) = det(P)^-1 · det(L) · det(U) = (-1)^2 · 1 · 8 = 8
```

This is exactly what `Matrix<K>::determinant()` computes in one pass, without ever building `L`: it tracks `det *= -1` on each swap and `det *= pivot_val` when it selects a pivot, then normalises the pivot row by that same pivot (the two cancel, so the value is untouched). The multipliers are local to the elimination loop — they matter for `L`, but `det(L) = 1` means they can never change the result.

#### 1. Why Do We Need LU Reduction to Find the Determinant?

To understand why Gaussian elimination / LU reduction is the standard numerical method for finding determinants, we must examine the computational breakdown of alternative approaches, the geometric beauty of triangular matrices, and the volume-preserving nature of elementary shears.

##### A. The Curse of Dimensionality: Factorial ($O(n!)$) vs. Polynomial ($O(n^3)$)
Historically and definitionally, the determinant can be calculated in two classical ways:
1. **The Leibniz Formula:**
   $$\det(A) = \sum_{\sigma \in S_n} \operatorname{sgn}(\sigma) \prod_{i=1}^n A_{i, \sigma(i)}$$
   This explicitly sums over all $n!$ permutations of the symmetric group $S_n$.
2. **Laplace Cofactor Expansion:**
   $$\det(A) = \sum_{j=1}^n (-1)^{i+j} A_{ij} M_{ij}$$
   Expanding recursively along a row or column requires evaluating $n$ subdeterminants of size $(n-1) \times (n-1)$, producing the recurrence $T(n) = n \cdot T(n-1) \implies O(n!)$ (or $O(4^n)$ with dynamic programming).

**The Physical Impossibility of Factorial Scaling:**
* For $n = 3$: $3! = 6$ operations (tractable by hand via Sarrus' rule).
* For $n = 10$: $10! \approx 3.63 \times 10^6$ operations (~3.6 milliseconds).
* For $n = 20$: $20! \approx 2.43 \times 10^{18}$ operations. At 10 billion operations per second (10 GHz compute cluster), direct computation takes **over 7.7 years** of continuous CPU execution for a single $20 \times 20$ matrix!
* For $n = 50$: $50! \approx 3.04 \times 10^{64}$ operations (exceeds the age of the universe in picoseconds).
* For $n = 100$: $100! \approx 9.33 \times 10^{157}$ operations (vastly exceeds the estimated $10^{80}$ atoms in the observable universe).

In stark contrast, **Gaussian / LU reduction costs only $\approx \frac{2}{3} n^3$ floating-point operations**:
* For $n = 20$: $\approx \frac{2}{3}(8000) \approx 5,333$ operations (**< 1 microsecond** vs 7.7 years!).
* For $n = 100$: $\approx 6.7 \times 10^5$ operations (**less than 1 millisecond** vs $10^{157}$ operations!).

##### B. The Magic of Triangular Matrices: Collapsing $n!$ Terms into $n$
Why do we reduce specifically to an upper triangular matrix $U$?
In an upper triangular matrix, all elements below the main diagonal are zero ($U_{ij} = 0$ whenever $i > j$).
When evaluating the Leibniz permutation sum on $U$:
$$\det(U) = \sum_{\sigma \in S_n} \operatorname{sgn}(\sigma) U_{1, \sigma(1)} U_{2, \sigma(2)} \cdots U_{n, \sigma(n)}$$
* In the bottom row ($i = n$), $U_{n, j} = 0$ for all $j < n$. Thus, the only non-zero choice for $\sigma(n)$ is $n$.
* Moving to row $n - 1$: since $\sigma(n) = n$, the only remaining non-zero entry is $\sigma(n - 1) = n - 1$.
* By backwards induction, if any $\sigma(k) \neq k$, that permutation product encounters at least one zero entry from the lower triangle and vanishes.
* Therefore, the **only non-zero permutation** in the entire symmetric group $S_n$ is the identity permutation $\sigma = \text{id} = (1, 2, \dots, n)$ with $\operatorname{sgn}(\text{id}) = +1$!

All other $(n! - 1)$ permutations vanish identically, collapsing the factorial sum into a trivial $O(n)$ diagonal product:
$$\det(U) = \prod_{i=1}^n U_{ii} = U_{11} \cdot U_{22} \cdots U_{nn}$$

##### C. The Geometric Principle: Cavalieri's Principle & Volume-Preserving Shears
How can we transform an arbitrary dense matrix $A$ into an upper triangular matrix $U$ without altering its determinant?
Geometrically, $|\det(A)|$ represents the **$n$-dimensional hyper-volume** of the parallelepiped spanned by the row vectors $R_1, \dots, R_n$.
* An elementary elimination step $R_i \leftarrow R_i - \lambda R_j$ corresponds to shifting row $i$ parallel to row $j$.
* By **Cavalieri's Principle** generalized to $n$ dimensions: shearing a geometric body parallel to a base does not alter its height or hyper-volume!
* Algebraically, the elementary shear matrix $M_{ij}(-\lambda) = I - \lambda e_i e_j^T$ is a unit lower triangular matrix with $1$s on the diagonal:
  $$\det(M_{ij}(-\lambda)) = 1$$
* By the Cauchy-Binet multiplicative theorem:
  $$\det(M_{ij} A) = \det(M_{ij}) \cdot \det(A) = 1 \cdot \det(A) = \det(A)$$
Row elimination is a **volume-preserving shear** that zeroes out off-diagonal coordinates while leaving the determinant strictly invariant.

##### D. The $P A = L U$ Factorization Theorem
By applying a sequence of row transpositions $P$ and shears $L^{-1}$, Gaussian elimination factors any square matrix $A$ into:
$$P A = L U$$
where:
* $P$ is a permutation matrix encoding $s$ row transpositions ($\det(P) = (-1)^s$).
* $L$ is a **unit lower triangular** matrix containing all shear multipliers ($\det(L) = \prod_{i=1}^n L_{ii} = 1$).
* $U$ is an **upper triangular** matrix containing the pivots on its diagonal ($\det(U) = \prod_{i=1}^n U_{ii}$).

Taking the determinant of both sides:
$$\det(P A) = \det(L U) \implies \det(P)\det(A) = \det(L)\det(U)$$
$$(-1)^s \det(A) = 1 \cdot \prod_{i=1}^n U_{ii} \implies \det(A) = (-1)^s \prod_{i=1}^n U_{ii}$$

##### E. Numerical Stability vs. Catastrophic Cancellation
Beyond time complexity, direct Laplace cofactor expansion is notoriously unstable in finite-precision floating-point arithmetic. It sums alternating large positive and negative numbers that cancel out, causing catastrophic loss of significance. In contrast, LU reduction with partial pivoting ensures the multipliers satisfy $|\lambda| \le 1$, bounding error growth and providing provable backward stability.

#### 2. Where Code Meets Theorem: Streamlined In-Place LU Reduction
* **Code Reference:** `include/Matrix.tpp:325-367` (`Matrix<K>::determinant`).

```
Algorithm Execution Example:
           [  8   5  -2 ]
Matrix A = [  4   7  20 ]
           [  7   6   1 ]

Step 1 (Pivot = 8):
  - det *= 8
  - Scale Row 0: [ 1, 0.625, -0.25 ]
  - Eliminate rows below (1 and 2):
           [ 1   0.625  -0.25 ]
           [ 0    4.5    21.0 ]
           [ 0   1.625   2.75 ]

Step 2 (Pivot = 4.5):
  - det *= 4.5  (det = 8 * 4.5 = 36)
  - Scale Row 1: [ 0, 1, 4.6667 ]
  - Eliminate row below (2):
           [ 1   0.625  -0.25 ]
           [ 0     1    4.6667]
           [ 0     0    -4.833]

Step 3 (Pivot = -4.833):
  - det *= -4.833  (det = 36 * -4.833 = -174.0)
Final Result: det(A) = -174
```

* **No Explicit $L$ Storage:** Since $\det(L) = 1$ unconditionally, there is no need to store $L$ in auxiliary memory.
* **Sign and Pivot Tracking:**
  - On row swap: `det *= K(-1)` in line 345 (tracking $\det(P)$).
  - On pivot selection: `det *= pivot_val` in line 349, compensating for the row scaling $R_{\text{pivot}} \leftarrow R_{\text{pivot}} / \text{pivot\_val}$.
* **Forward Elimination Only ($i = \text{pivot\_row} + 1 \dots n$):**
  Unlike RREF in Ex 10, the loop in line 354 only eliminates entries **below** the pivot:
  ```cpp
  for (std::size_t i = pivot_row + 1; i < res.rows; ++i) {
      K factor = res(i, j);
      for (std::size_t k = j; k < res.cols; ++k) {
          res(i, k) = std::fma(-factor, res(pivot_row, k), res(i, k));
      }
  }
  ```
  Eliminating above the diagonal is redundant because the determinant of an upper triangular matrix depends **exclusively on the main diagonal entries**. This forward-only approach cuts floating-point operations in half.
* **Singularity Detection:**
  In line 339, if $\max |A_{i, j}| < 10^{-9}$, no non-zero pivot exists. By the Rank-Nullity theorem, $\ker(A) \neq \{\mathbf{0}\}$, the column vectors are linearly dependent, and the transformation collapses hyper-volume: the function immediately returns $0$.
* **Complexity:** Time $O(n^3)$, Auxiliary Space $O(n^2)$.

---

### Comparative Analysis: Ex 10 (RREF) vs. Ex 11 (Determinant)

| Dimension | Ex 10: `row_echelon()` (RREF) | Ex 11: `determinant()` (LU Reduction) |
| :--- | :--- | :--- |
| **Mathematical Goal** | Unique canonical subspace representation | Scalar hyper-volume scaling factor |
| **Target Matrix Form** | Reduced Row-Echelon Form (Identity blocks) | Upper Triangular Form ($U$) |
| **Pivoting Strategy** | Partial Pivoting ($\max \|A_{i, j}\|$) | Partial Pivoting ($\max \|A_{i, j}\|$) |
| **Sign Tracking** | Discarded (row swaps preserve subspace span) | Essential: `det *= -1` on row swaps |
| **Normalization** | Row divided by pivot (leading 1s required) | Scaled by pivot, but accumulated into `det` |
| **Annihilation Direction** | **Bidirectional:** Above and Below ($i \neq \text{pivot}$) | **Forward Only:** Strictly Below ($i > \text{pivot}$) |
| **Zero Pivot Case** | Advances to next column (`continue`) | Returns scalar $0$ immediately (singular matrix) |
| **Arithmetic Primitive** | `std::fma(-factor, R_pivot, R_i)` | `std::fma(-factor, R_pivot, R_i)` |
| **Complexity** | $O(n^3)$ time, $O(n^2)$ space | $O(n^3)$ time, $O(n^2)$ space |

---

### Ex 12: Matrix Inverse

![Ex 12 — animated illustration](assets/ex12-inverse.gif)

*Applying $A$ then $A^{-1}$ sends every point home: $A^{-1}A = I$.*

#### 1. Mathematical Theory
* **General Linear Group $GL_n(K)$:** A square matrix $A$ is invertible if and only if $\det(A) \neq 0$, or equivalently $\operatorname{rank}(A) = n$.
* **Gauss-Jordan Inversion Theorem:** Form the augmented block matrix $[A \mid I_n]$. Applying elementary row operations $E = E_k \cdots E_1$ such that $E A = I_n$ yields:
  $$E [A \mid I_n] = [E A \mid E I_n] = [I_n \mid A^{-1}]$$

#### 2. Where Code Meets Theorem
* **Code Reference:** `include/Matrix.tpp:376-428` (`Matrix<K>::inverse`).
* Allocates augmented matrix `combined(n, 2 * n)`.
* Executes full Gauss-Jordan elimination with partial pivoting. If a pivot column contains no non-zero element ($|A_{i, j}| < 10^{-9}$), it throws `std::runtime_error("Matrix is singular")`.
* Slices out the right $n \times n$ block to return $A^{-1}$.
* **Complexity:** Time $O(n^3)$, Auxiliary Space $O(n^2)$.

---

### Ex 13: Rank

![Ex 13 — animated illustration](assets/ex13-rank.gif)

*Rank is the dimension of the image: a rank-1 map collapses the plane onto a line.*

#### 1. Mathematical Theory
* **Dimension of the Image:**
  $$\operatorname{rank}(A) = \dim(\operatorname{col}(A)) = \dim(\operatorname{row}(A))$$
* **The Rank-Nullity Theorem:**
  For linear map $T: K^n \to K^m$ represented by matrix $A$:
  $$\operatorname{rank}(A) + \operatorname{nullity}(A) = n$$
* Because row operations correspond to multiplication by invertible matrices, they preserve the row space $\operatorname{span}(R_1, \dots, R_m)$. Therefore, the rank equals the number of non-zero rows in its RREF.

#### 2. Where Code Meets Theorem
* **Code Reference:** `include/Matrix.tpp:435-449` (`Matrix<K>::rank`).
* Calls `row_echelon()` and tallies rows containing at least one entry exceeding numerical epsilon ($|x| > 10^{-9}$).
* **Complexity:** Time $O(n^3)$, Auxiliary Space $O(n^2)$.

---

### Ex 14: Perspective Projection Matrix (Bonus)

![Ex 14 — animated illustration](assets/ex14-projection.gif)

*Perspective projection divides by depth, so identical objects shrink as $z$ grows.*

#### 1. Mathematical Theory
* **Projective Space $\mathbb{P}^3$:** In Euclidean geometry, parallel lines never intersect. Projective geometry appends points at infinity via homogeneous coordinates:
  $$(x, y, z, w)^T \sim \left(\frac{x}{w}, \frac{y}{w}, \frac{z}{w}, 1\right)^T$$
* **Viewing Frustum to NDC (Normalized Device Coordinates):**
  Given Field of View $\theta_{\text{fov}}$, Aspect Ratio $r = \frac{\text{width}}{\text{height}}$, Near plane $n$, and Far plane $f$:
  - Focal length: $S = \frac{1}{\tan(\theta_{\text{fov}} / 2)}$
  - Perspective foreshortening divides by depth ($w' = -z$).
  - Mapping the frustum to the standard clipping volume $[-1, 1]^3$ yields:
    $$P = \begin{pmatrix}
    \frac{1}{r \tan(\theta/2)} & 0 & 0 & 0 \\
    0 & \frac{1}{\tan(\theta/2)} & 0 & 0 \\
    0 & 0 & \frac{-(f + n)}{f - n} & \frac{-2fn}{f - n} \\
    0 & 0 & -1 & 0
    \end{pmatrix}$$

#### 2. Where Code Meets Theorem
* **Code Reference:** `include/Matrix.tpp:589-603` (`projection`).
* Uses `std::tan(fov * 0.5f)` and computes depth scaling with `range_inv = 1.0f / (near - far)`.
* Adheres to the column-major layout required by graphics pipelines and the project guideline:
  ```cpp
  res(0, 0) = K(f / ratio);
  res(1, 1) = K(f);
  res(2, 2) = K((far + near) * range_inv);
  res(3, 2) = K(2.0f * far * near * range_inv);
  res(2, 3) = K(-1.0f);
  res(3, 3) = K(0.0f);
  ```
* **Complexity:** $O(1)$ time and space.

---

### Ex 15: Complex Vector Spaces (Bonus)

![Ex 15 — animated illustration](assets/ex15-complex.gif)

*Multiplying by a complex number rotates and scales — the field stays closed.*

#### 1. Mathematical Theory
* **Algebraic Field Extension $\mathbb{R} \hookrightarrow \mathbb{C}$:**
  The real numbers $\mathbb{R}$ are not algebraically closed. Adjoining $i = \sqrt{-1}$ defines the field $\mathbb{C} \cong \mathbb{R}[x] / (x^2 + 1)$.
  - Multiplication: $(a + bi)(c + di) = (ac - bd) + (ad + bc)i$
  - Division (Multiplication by conjugate):
    $$\frac{a + bi}{c + di} = \frac{(a + bi)(c - di)}{c^2 + d^2} = \frac{ac + bd}{c^2 + d^2} + \frac{bc - ad}{c^2 + d^2}i$$
  - Modulus: $|a + bi| = \sqrt{a^2 + b^2}$
* **Generality Theorem of Linear Algebra:**
  Because the theorems of linear algebra (vector addition, scaling, inner products, Gaussian elimination, determinants, rank, inverse) depend exclusively on the field axioms $(K, +, \cdot, 0, 1)$, any matrix/vector algorithm valid over $\mathbb{R}$ remains provably valid over $\mathbb{C}$.

#### 2. Where Code Meets Theorem
* **Code Reference:** `include/Complex.hpp`, `include/Complex.tpp`, and `tests/test_ex15.cpp`.
* Implements the custom `Complex` struct with operator overloads (`+`, `-`, `*`, `/`, `+=`, `-=`, `*=`, `/=`).
* Satisfies the C++20 `ScalarType` concept:
  - `Vector<Complex>` and `Matrix<Complex>` instantiate seamlessly without modifying any vector or matrix class implementation.
  - Compile-time branches (`if constexpr (std::is_same_v<K, float>)` and `std::is_floating_point_v<K>`) gracefully fall back to generic complex operators, demonstrating full generic field abstraction.

---

## Summary Complexity & Constraints Matrix

| Ex | Operation | Mathematical Structure / Theorem | Time | Space | Permitted Math | Implementation Mechanism |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **00** | Add, Sub, Scale | Abelian Group & Field Action | $O(n)$ | $O(n)$ | None | AVX2 / ARM NEON SIMD via `if constexpr` |
| **01** | Linear Combination | Linear Span $\sum \alpha_j v_j$ | $O(n)$ | $O(n)$ | `fma` | Single-rounding `std::fma` hardware execution |
| **02** | Linear Interpolation | Convex / Affine Combination | $O(n)$ | $O(n)$ | `fma` | Boundary-exact $u + t(v - u)$ with `std::fma` |
| **03** | Dot Product | Inner Product Space $\langle u, v \rangle$ | $O(n)$ | $O(1)$ | `fma` | Hardware FMA reduction loop mapped to `operator*` |
| **04** | Vector Norms | $L^1, L^2, L^\infty$ Normed Spaces | $O(n)$ | $O(1)$ | `fma`, `pow`, `max` | `std::pow(res, 0.5f)` avoids forbidden `<cmath>` `sqrt` |
| **05** | Cosine Similarity | Cauchy-Schwarz Inequality | $O(n)$ | $O(1)$ | `fma` | Derived purely via inner product and $L^2$ norm |
| **06** | Cross Product | Exterior Algebra / Hodge Dual $\star(u \wedge v)$ | $O(1)$ | $O(1)$ | `fma` | 3D formal determinant with dimension validation |
| **07** | Matrix Multiplication | Composition of Linear Maps | $O(nmp)$ | $O(np)$ | `fma` | $IKJ$ loop reordering for contiguous cache lines |
| **08** | Trace | Spectral Invariant $\operatorname{tr}(A) = \sum \lambda_i$ | $O(n)$ | $O(1)$ | None | Diagonal traversal with $i \cdot (n + 1)$ stride |
| **09** | Transpose | Dual Map $T^* \in \mathcal{L}(W^*, V^*)$ | $O(nm)$ | $O(nm)$ | None | Coordinate transposition $(r, c) \mapsto (c, r)$ |
| **10** | Row Echelon (RREF) | Canonical Gauss-Jordan Form | $O(n^3)$ | $O(n^2)$ | None | Partial pivoting $\max(A_{i, j})$ for stability |
| **11** | Determinant | Alternating Multilinear $n$-form | $O(n^3)$ | $O(n^2)$ | `fma` | Gaussian forward elimination tracking row swap signs |
| **12** | Inverse | Matrix Group $GL_n(K)$ Inversion | $O(n^3)$ | $O(n^2)$ | `fma` | Gauss-Jordan on $[A \mid I_n]$, throwing on singularity |
| **13** | Rank | Rank-Nullity: $\dim(\operatorname{im} T)$ | $O(n^3)$ | $O(n^2)$ | None | Non-zero pivot counting on `row_echelon()` |
| **14** | Projection (Bonus) | Projective Geometry $\mathbb{P}^3 \to [-1, 1]^3$ | $O(1)$ | $O(1)$ | `tan`, `fma` | Frustum mapping in column-major layout |
| **15** | Complex Spaces (Bonus)| Field Extension $\mathbb{R} \hookrightarrow \mathbb{C}$ | Generic | Generic | N/A | Generic instantiation via C++20 `ScalarType` |
