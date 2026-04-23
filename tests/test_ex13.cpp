#include "../include/Matrix.hpp"
#include <iostream>
#include <cassert>

int main() {
    Matrix<float> u({{1.0f, 0.0f}, {0.0f, 1.0f}});
    std::cout << u.rank() << std::endl;
    assert(u.rank() == 2);

    Matrix<float> u2({{1.0f, 2.0f}, {3.0f, 4.0f}});
    std::cout << u2.rank() << std::endl;
    assert(u2.rank() == 2);

    Matrix<float> u3({{1.0f, 2.0f}, {2.0f, 4.0f}});
    std::cout << u3.rank() << std::endl;
    assert(u3.rank() == 1);

    Matrix<float> u4({{8.0f, 5.0f, -2.0f, 4.0f, 28.0f},
                      {4.0f, 2.5f, 20.0f, 4.0f, -4.0f},
                      {8.0f, 5.0f, 1.0f, 4.0f, 17.0f}});
    std::cout << u4.rank() << std::endl;
    assert(u4.rank() == 3);

    std::cout << "ex13 tests passed!" << std::endl;
    return 0;
}
