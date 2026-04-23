#include "../include/Vector.hpp"
#include "../include/Matrix.hpp"
#include <iostream>
#include <cassert>

int main() {
    try {
        std::cout << "Testing Vector add, sub, scl..." << std::endl;
        Vector<float> v1({1.0f, 2.0f, 3.0f});
        Vector<float> v2({4.0f, 5.0f, 6.0f});

        v1.add(v2);
        std::cout << "v1.add(v2): " << v1 << std::endl;
        assert(v1 == Vector<float>({5.0f, 7.0f, 9.0f}));

        v1.sub(v2);
        std::cout << "v1.sub(v2): " << v1 << std::endl;
        assert(v1 == Vector<float>({1.0f, 2.0f, 3.0f}));

        v1.scl(2.0f);
        std::cout << "v1.scl(2.0f): " << v1 << std::endl;
        assert(v1 == Vector<float>({2.0f, 4.0f, 6.0f}));

        std::cout << "Testing Matrix add, sub, scl..." << std::endl;
        Matrix<float> m1({{1.0f, 2.0f}, {3.0f, 4.0f}});
        Matrix<float> m2({{5.0f, 6.0f}, {7.0f, 8.0f}});

        m1.add(m2);
        std::cout << "m1.add(m2):\n" << m1 << std::endl;
        assert(m1 == Matrix<float>({{6.0f, 8.0f}, {10.0f, 12.0f}}));

        m1.sub(m2);
        std::cout << "m1.sub(m2):\n" << m1 << std::endl;
        assert(m1 == Matrix<float>({{1.0f, 2.0f}, {3.0f, 4.0f}}));

        m1.scl(2.0f);
        std::cout << "m1.scl(2.0f):\n" << m1 << std::endl;
        assert(m1 == Matrix<float>({{2.0f, 4.0f}, {6.0f, 8.0f}}));

        std::cout << "Testing operator overloads..." << std::endl;
        Vector<float> v3 = v2 + Vector<float>({1.0f, 1.0f, 1.0f});
        std::cout << "v2 + {1, 1, 1}: " << v3 << std::endl;
        assert(v3 == Vector<float>({5.0f, 6.0f, 7.0f}));

        Matrix<float> m3 = m2 * 0.5f;
        std::cout << "m2 * 0.5f:\n" << m3 << std::endl;
        assert(m3 == Matrix<float>({{2.5f, 3.0f}, {3.5f, 4.0f}}));

        std::cout << "Testing SIMD (large vectors)..." << std::endl;
        const size_t N = 1000;
        Vector<float> v_large1(N);
        Vector<float> v_large2(N);
        for (size_t i = 0; i < N; ++i) {
            v_large1[i] = static_cast<float>(i);
            v_large2[i] = static_cast<float>(i) * 2.0f;
        }
        v_large1.add(v_large2);
        for (size_t i = 0; i < N; ++i) {
            assert(v_large1[i] == static_cast<float>(i) * 3.0f);
        }

        std::cout << "All tests for ex00 passed!" << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Test failed with exception: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
