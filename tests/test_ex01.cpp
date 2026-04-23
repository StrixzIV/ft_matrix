#include "../include/Vector.hpp"
#include <iostream>
#include <cassert>

int main() {
    Vector<float> e1({1.0f, 0.0f, 0.0f});
    Vector<float> e2({0.0f, 1.0f, 0.0f});
    Vector<float> e3({0.0f, 0.0f, 1.0f});

    Vector<float> v = linear_combination<float>({e1, e2, e3}, {10.0f, -2.0f, 0.5f});
    std::cout << v << std::endl;
    assert(v == Vector<float>({10.0f, -2.0f, 0.5f}));

    Vector<float> v1({1.0f, 2.0f, 3.0f});
    Vector<float> v2({0.0f, 10.0f, -100.0f});
    Vector<float> v3 = linear_combination<float>({v1, v2}, {10.0f, -2.0f});
    std::cout << v3 << std::endl;
    assert(v3 == Vector<float>({10.0f, 0.0f, 230.0f}));

    std::cout << "ex01 tests passed!" << std::endl;
    return 0;
}
