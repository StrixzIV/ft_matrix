#include "../include/Vector.hpp"
#include <iostream>
#include <cassert>

int main() {
    Vector<float> u({0.0f, 0.0f, 0.0f});
    Vector<float> v({1.0f, 1.0f, 1.0f});
    std::cout << cross_product(u, v) << std::endl;
    assert(cross_product(u, v) == Vector<float>({0.0f, 0.0f, 0.0f}));

    Vector<float> u2({1.0f, 0.0f, 0.0f});
    Vector<float> v2({0.0f, 1.0f, 0.0f});
    std::cout << cross_product(u2, v2) << std::endl;
    assert(cross_product(u2, v2) == Vector<float>({0.0f, 0.0f, 1.0f}));

    Vector<float> u3({1.0f, 2.0f, 3.0f});
    Vector<float> v3({4.0f, 5.0f, 6.0f});
    std::cout << cross_product(u3, v3) << std::endl;
    assert(cross_product(u3, v3) == Vector<float>({-3.0f, 6.0f, -3.0f}));

    Vector<float> u4({4.0f, 2.0f, -3.0f});
    Vector<float> v4({1.0f, 3.0f, 1.0f});
    std::cout << cross_product(u4, v4) << std::endl;
    assert(cross_product(u4, v4) == Vector<float>({11.0f, -7.0f, 10.0f}));

    std::cout << "ex06 tests passed!" << std::endl;
    return 0;
}
