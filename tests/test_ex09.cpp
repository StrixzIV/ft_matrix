#include "../include/Matrix.hpp"
#include <iostream>
#include <cassert>

int main() {
    Matrix<float> u({{1.0f, 0.0f}, {0.0f, 1.0f}});
    std::cout << u.transpose() << std::endl;
    assert(u.transpose() == Matrix<float>({{1.0f, 0.0f}, {0.0f, 1.0f}}));

    Matrix<float> u2({{1.0f, 2.0f}, {3.0f, 4.0f}});
    std::cout << u2.transpose() << std::endl;
    assert(u2.transpose() == Matrix<float>({{1.0f, 3.0f}, {2.0f, 4.0f}}));

    Matrix<float> u3({{1.0f, 2.0f, 3.0f}, {4.0f, 5.0f, 6.0f}});
    std::cout << u3.transpose() << std::endl;
    assert(u3.transpose() == Matrix<float>({{1.0f, 4.0f}, {2.0f, 5.0f}, {3.0f, 6.0f}}));

    std::cout << "ex09 tests passed!" << std::endl;
    return 0;
}
