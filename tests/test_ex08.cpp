#include "../include/Matrix.hpp"
#include <iostream>
#include <cassert>

int main() {
    Matrix<float> u({{1.0f, 0.0f}, {0.0f, 1.0f}});
    std::cout << u.trace() << std::endl;
    assert(u.trace() == 2.0f);

    Matrix<float> u2({{2.0f, -5.0f, 0.0f}, {4.0f, 3.0f, 7.0f}, {-2.0f, 3.0f, 4.0f}});
    std::cout << u2.trace() << std::endl;
    assert(u2.trace() == 9.0f);

    std::cout << "ex08 tests passed!" << std::endl;
    return 0;
}
