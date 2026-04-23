#include "../include/Matrix.hpp"
#include <iostream>
#include <cassert>

int main() {
    Matrix<float> u({{1.0f, 0.0f}, {0.0f, 1.0f}});
    std::cout << u.inverse() << std::endl;
    assert(u.inverse() == Matrix<float>({{1.0f, 0.0f}, {0.0f, 1.0f}}));

    Matrix<float> u2({{2.0f, 0.0f}, {0.0f, 2.0f}});
    std::cout << u2.inverse() << std::endl;
    assert(u2.inverse() == Matrix<float>({{0.5f, 0.0f}, {0.0f, 0.5f}}));

    Matrix<float> u3({{8.0f, 5.0f, -2.0f}, {4.0f, 7.0f, 20.0f}, {7.0f, 6.0f, 1.0f}});
    std::cout << u3.inverse() << std::endl;
    Matrix<float> inv_u3 = u3.inverse();
    Matrix<float> id = u3 * inv_u3;
    std::cout << "u3 * u3.inverse():\n" << id << std::endl;
    assert(id == Matrix<float>({{1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 1.0f}}));

    std::cout << "ex12 tests passed!" << std::endl;
    return 0;
}
