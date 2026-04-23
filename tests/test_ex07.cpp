#include "../include/Matrix.hpp"
#include <iostream>
#include <cassert>

int main() {
    Matrix<float> u({{1.0f, 0.0f}, {0.0f, 1.0f}});
    Vector<float> v({4.0f, 2.0f});
    std::cout << u.mul_vec(v) << std::endl;
    assert(u.mul_vec(v) == Vector<float>({4.0f, 2.0f}));

    Matrix<float> u2({{2.0f, 0.0f}, {0.0f, 2.0f}});
    Vector<float> v2({4.0f, 2.0f});
    std::cout << u2.mul_vec(v2) << std::endl;
    assert(u2.mul_vec(v2) == Vector<float>({8.0f, 4.0f}));

    Matrix<float> u3({{2.0f, -2.0f}, {-2.0f, 2.0f}});
    Vector<float> v3({4.0f, 2.0f});
    std::cout << u3.mul_vec(v3) << std::endl;
    assert(u3.mul_vec(v3) == Vector<float>({4.0f, -4.0f}));

    Matrix<float> u4({{1.0f, 0.0f}, {0.0f, 1.0f}});
    Matrix<float> v4({{1.0f, 0.0f}, {0.0f, 1.0f}});
    std::cout << u4.mul_mat(v4) << std::endl;
    assert(u4.mul_mat(v4) == Matrix<float>({{1.0f, 0.0f}, {0.0f, 1.0f}}));

    Matrix<float> u5({{1.0f, 0.0f}, {0.0f, 1.0f}});
    Matrix<float> v5({{2.0f, 1.0f}, {4.0f, 2.0f}});
    std::cout << u5.mul_mat(v5) << std::endl;
    assert(u5.mul_mat(v5) == Matrix<float>({{2.0f, 1.0f}, {4.0f, 2.0f}}));

    Matrix<float> u6({{3.0f, -5.0f}, {6.0f, 8.0f}});
    Matrix<float> v6({{2.0f, 1.0f}, {4.0f, 2.0f}});
    std::cout << u6.mul_mat(v6) << std::endl;
    assert(u6.mul_mat(v6) == Matrix<float>({{-14.0f, -7.0f}, {44.0f, 22.0f}}));

    std::cout << "ex07 tests passed!" << std::endl;
    return 0;
}
