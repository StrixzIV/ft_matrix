#include "../include/Vector.hpp"
#include <iostream>
#include <cassert>
#include <cmath>

int main() {
    Vector<float> u({1.0f, 0.0f});
    Vector<float> v({1.0f, 0.0f});
    std::cout << angle_cos(u, v) << std::endl;
    assert(std::abs(angle_cos(u, v) - 1.0f) < 1e-5);

    Vector<float> u2({1.0f, 0.0f});
    Vector<float> v2({0.0f, 1.0f});
    std::cout << angle_cos(u2, v2) << std::endl;
    assert(std::abs(angle_cos(u2, v2) - 0.0f) < 1e-5);

    Vector<float> u3({-1.0f, 1.0f});
    Vector<float> v3({1.0f, -1.0f});
    std::cout << angle_cos(u3, v3) << std::endl;
    assert(std::abs(angle_cos(u3, v3) - (-1.0f)) < 1e-5);

    Vector<float> u4({2.0f, 1.0f});
    Vector<float> v4({4.0f, 2.0f});
    std::cout << angle_cos(u4, v4) << std::endl;
    assert(std::abs(angle_cos(u4, v4) - 1.0f) < 1e-5);

    Vector<float> u5({1.0f, 2.0f, 3.0f});
    Vector<float> v5({4.0f, 5.0f, 6.0f});
    std::cout << angle_cos(u5, v5) << std::endl;
    assert(std::abs(angle_cos(u5, v5) - 0.974631846f) < 1e-5);

    std::cout << "ex05 tests passed!" << std::endl;
    return 0;
}
