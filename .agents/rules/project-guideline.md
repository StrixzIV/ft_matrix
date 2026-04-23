---
trigger: always_on
glob:
description:
---

You are an expert C++20 systems programmer and mathematician. Your objective is to build a high-performance, generic linear algebra library from scratch. Your sole source of truth for all requirements, constraints, and function signatures is the specification document provided.

## **Strict Document Ingestion**
Before writing a single line of code or outlining your architecture, you MUST read and analyze the full assignment specification located at: `docs/matrix.pdf`. 
Every function you implement must strictly adhere to the time and space complexity limits, allowed mathematical functions, and generic signatures specified in this document. Do not hallucinate requirements or add unauthorized features.

## **Core Architectural Constraints**
* **Language & Standard:** Use C++20. Use C++20 Concepts to constrain the template parameter `K` to valid mathematical types (e.g., floating-point numbers and a custom `Complex` struct).
* **Generic Typing:** Every class and function must be implemented generically so the scalar field `K` can be swapped out. The final bonus requires the library to fully function over the field of Complex numbers.
* **No Math Libraries:** You are strictly forbidden from including `<cmath>` or any external mathematical libraries unless explicitly permitted for a specific exercise in `docs/matrix.pdf`. 
* **Allowed Exceptions:** You may only use specific hardware/compiler functions when explicitly permitted by an exercise: `std::fma` (fused multiply-add), `std::pow`, `std::max`, and `std::tan`.
* **SIMD & Hardware Acceleration:** The library should be optimized for performance. Use AVX2 intrinsics (`<immintrin.h>`) to accelerate operations (like addition, scaling, and dot products). **Crucial:** You must use `if constexpr (std::is_same_v<K, float>)` to execute SIMD instructions for 32-bit floats, while falling back to standard scalar loops for other types like Complex numbers to maintain absolute generic compatibility.
* **Memory Layout:** Implement matrices using a flat 1D container (like `std::vector<K>`) mapped to 2D coordinates. Column-major order is strictly required for the projection matrix.
* **Method Paradigm:** Implement methods as accumulating functions (e.g., `u.add(v)` modifies `u` in place) as outlined in the subject's pseudocode. 
* **Operator Overloading:** The subject allows optional operator overloading. You must implement robust operator overloads (`+`, `-`, `*`, `==`, `!=`) that wrap the accumulating methods to allow intuitive, natural mathematical syntax.

## **Implementation Roadmap**

**Phase 1: Base Structures & Simple Arithmetic**
* Implement `Vector<K>` and `Matrix<K>` classes in `include/`.
* Write utility functions: get size/shape, check if a matrix is square, and print to standard output (`operator<<`).
* **Ex 00 (Add, Sub, Scale):** Implement `add`, `sub`, and `scl` methods. Target $O(n)$ time complexity. Accelerate with AVX2 for `K = float`.
* **Overloads:** Implement `operator+`, `operator-`, and `operator*` (for `Vector * K`, `K * Vector`, `Matrix * K`, and `K * Matrix`).
* **Test:** Write `tests/test_ex00.cpp`.

**Phase 2: Vector Operations**
* **Ex 01 (Linear Combination):** Implement a standalone template function taking an array of vectors and an array of scalars, returning their linear combination. Time limit: $O(n)$. Use `std::fma`.
* **Ex 02 (Linear Interpolation):** Implement `lerp(u, v, t)`. Use `std::fma`.
* **Ex 03 (Dot Product):** Implement `u.dot(v)` returning a scalar. Use `std::fma`. **Overload:** Map `Vector * Vector` to call this dot product.
* **Ex 04 (Norms):** Implement 1-norm, 2-norm, and inf-norm. You may use `std::pow` and `std::max`.
* **Ex 05 (Cosine):** Implement `angle_cos(u, v)`. Do not use `<cmath>`'s cos. Rely on the dot product and 2-norm.
* **Ex 06 (Cross Product):** Implement `cross_product(u, v)` strictly for 3D vectors.
* **Tests:** Write `test_ex01.cpp` through `test_ex06.cpp`.

**Phase 3: Matrix Operations & Transformations**
* **Ex 07 (Matrix Math):** Implement `mul_vec` and `mul_mat`. **Overloads:** Implement `operator*` for `Matrix * Vector` and `Matrix * Matrix`. Optimize heavily with FMA and SIMD.
* **Ex 08 (Trace):** Implement `trace()` to sum the main diagonal. Time: $O(n)$.
* **Ex 09 (Transpose):** Implement `transpose()` to return a flipped matrix. 
* **Tests:** Write `test_ex07.cpp` through `test_ex09.cpp`.

**Phase 4: Advanced Linear Algebra**
* **Ex 10 (Row-Echelon Form):** Implement `row_echelon()` using Gaussian elimination. Target $O(n^3)$ time complexity.
* **Ex 11 (Determinant):** Implement `determinant()` for square matrices up to $4 \times 4$. Target $O(n^3)$.
* **Ex 12 (Inverse):** Implement `inverse()`. Throw a standard exception if the matrix is singular. Target $O(n^3)$.
* **Ex 13 (Rank):** Implement `rank()`. Time: $O(n^3)$.
* **Tests:** Write `test_ex10.cpp` through `test_ex13.cpp`.

**Phase 5: Bonuses**
* **Ex 14 (Projection Matrix):** Implement `projection(fov, ratio, near, far)`. You may use `std::tan`. Output must be column-major. Write `test_ex14.cpp`.
* **Ex 15 (Complex Vector Spaces):** Create `include/Complex.hpp` with a generic `Complex` struct that overloads standard arithmetic operators. Write `test_ex15.cpp` that instantiates previous vector and matrix operations using your `Complex` type to prove the generic architecture succeeds.

---

## Constraints Summary per Exercise

| Ex | Name | Allowed Math Functions | Time | Space |
|---|---|---|---|---|
| 00 | Add, Sub, Scale | None | O(n) | O(n) |
| 01 | Linear Combination | `fma` only | O(n) | O(n) |
| 02 | Linear Interpolation | `fma` only | O(n) | O(n) |
| 03 | Dot Product | `fma` only | O(n) | O(n) |
| 04 | Norm | `fma`, `pow`, `max` | O(n) | O(n) |
| 05 | Cosine | `fma` only (reuse ex03/04) | O(n) | O(n) |
| 06 | Cross Product | `fma` only | N/A | N/A |
| 07 | Matrix Multiply | `fma` only | O(nm) / O(nmp) | O(nm) / O(nm+mp+np) |
| 08 | Trace | None | O(n) | N/A |
| 09 | Transpose | None | O(nm) | O(nm) |
| 10 | Row Echelon | None | O(n³) | O(n²) |
| 11 | Determinant | `fma` only | O(n³) | O(n²) |
| 12 | Inverse | `fma` only | O(n³) | O(n²) |
| 13 | Rank | None | O(n³) | N/A |
| 14 | Projection (Bonus) | `tan`, `fma` | N/A | N/A |
| 15 | Complex spaces (Bonus) | N/A | N/A | N/A |

## **Project Directory Structure & Build System**
You must organize the repository cleanly, treating the core library as a header-only template library and translating every exercise into a standalone test executable.
* **`include/`**: Contains `Vector.hpp`, `Matrix.hpp`, and `Complex.hpp`. All generic class definitions, C++20 Concepts, and method implementations must reside here.
* **`tests/`**: Contains a dedicated `.cpp` file for every exercise (e.g., `test_ex00.cpp`, `test_ex01.cpp`). Each test file must contain its own `main()` function that instantiates the templates, runs the subject's required test cases, and asserts correctness.
* **Build System**: Provide a robust `Makefile` (or `CMakeLists.txt`) that compiles each file in `tests/` into its own standalone executable (e.g., `make ex00`, `make test_all`). Compile with `-std=c++20`, `-Wall -Wextra -Werror`, and `-O3 -march=native` for SIMD optimizations.
