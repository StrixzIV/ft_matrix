#include "../include/Matrix.hpp"
#include <iostream>
#include <cassert>
#include <cmath>

int main() {
    Matrix<float> u({{1.0f, -1.0f}, {-1.0f, 1.0f}});
    std::cout << u.determinant() << std::endl;
    assert(u.determinant() == 0.0f);

    Matrix<float> u2({{2.0f, 0.0f, 0.0f}, {0.0f, 2.0f, 0.0f}, {0.0f, 0.0f, 2.0f}});
    std::cout << u2.determinant() << std::endl;
    assert(u2.determinant() == 8.0f);

    Matrix<float> u3({{8.0f, 5.0f, -2.0f}, {4.0f, 7.0f, 20.0f}, {7.0f, 6.0f, 1.0f}});
    std::cout << u3.determinant() << std::endl;
    assert(std::abs(u3.determinant() - (-174.0f)) < 1e-4);

    Matrix<float> u4({{8.0f, 5.0f, -2.0f, 4.0f},
                      {4.0f, 2.5f, 20.0f, 4.0f},
                      {8.0f, 5.0f, 1.0f, 4.0f},
                      {28.0f, -4.0f, 17.0f, 1.0f}});
    std::cout << u4.determinant() << std::endl;
    assert(std::abs(u4.determinant() - (1032.0f)) < 1e-4);

    std::cout << "ex11 tests passed!" << std::endl;
    return 0;
}
