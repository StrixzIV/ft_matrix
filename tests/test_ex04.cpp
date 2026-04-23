#include "../include/Vector.hpp"
#include <iostream>
#include <cassert>
#include <cmath>

int main() {
    Vector<float> u({0.0f, 0.0f, 0.0f});
    std::cout << u.norm_1() << ", " << u.norm() << ", " << u.norm_inf() << std::endl;
    assert(u.norm_1() == 0.0f);
    assert(u.norm() == 0.0f);
    assert(u.norm_inf() == 0.0f);

    Vector<float> v({1.0f, 2.0f, 3.0f});
    std::cout << v.norm_1() << ", " << v.norm() << ", " << v.norm_inf() << std::endl;
    assert(v.norm_1() == 6.0f);
    assert(std::abs(v.norm() - 3.74165738f) < 1e-5);
    assert(v.norm_inf() == 3.0f);

    Vector<float> w({-1.0f, -2.0f});
    std::cout << w.norm_1() << ", " << w.norm() << ", " << w.norm_inf() << std::endl;
    assert(w.norm_1() == 3.0f);
    assert(std::abs(w.norm() - 2.236067977f) < 1e-5);
    assert(w.norm_inf() == 2.0f);

    std::cout << "ex04 tests passed!" << std::endl;
    return 0;
}
