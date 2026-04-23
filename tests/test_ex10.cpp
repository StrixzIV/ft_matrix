#include "../include/Matrix.hpp"
#include <iostream>
#include <cassert>

int main() {
    Matrix<float> u({{1.0f, 0.0f}, {0.0f, 1.0f}});
    std::cout << u.row_echelon() << std::endl;
    assert(u.row_echelon() == Matrix<float>({{1.0f, 0.0f}, {0.0f, 1.0f}}));

    Matrix<float> u2({{1.0f, 2.0f}, {3.0f, 4.0f}});
    std::cout << u2.row_echelon() << std::endl;
    assert(u2.row_echelon() == Matrix<float>({{1.0f, 0.0f}, {0.0f, 1.0f}}));

    Matrix<float> u3({{1.0f, 2.0f}, {2.0f, 4.0f}});
    std::cout << u3.row_echelon() << std::endl;
    assert(u3.row_echelon() == Matrix<float>({{1.0f, 2.0f}, {0.0f, 0.0f}}));

    Matrix<float> u4({{8.0f, 5.0f, -2.0f, 4.0f, 28.0f},
                      {4.0f, 2.5f, 20.0f, 4.0f, -4.0f},
                      {8.0f, 5.0f, 1.0f, 4.0f, 17.0f}});
    std::cout << u4.row_echelon() << std::endl;

    std::cout << "ex10 tests passed!" << std::endl;
    return 0;
}
