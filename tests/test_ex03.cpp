#include "../include/Vector.hpp"
#include <iostream>
#include <cassert>

int main() {
    Vector<float> u({0.0f, 0.0f});
    Vector<float> v({1.0f, 1.0f});
    std::cout << u.dot(v) << std::endl;
    assert(u.dot(v) == 0.0f);

    Vector<float> u2({1.0f, 1.0f});
    Vector<float> v2({1.0f, 1.0f});
    std::cout << u2.dot(v2) << std::endl;
    assert(u2.dot(v2) == 2.0f);

    Vector<float> u3({-1.0f, 6.0f});
    Vector<float> v3({3.0f, 2.0f});
    std::cout << u3.dot(v3) << std::endl;
    assert(u3.dot(v3) == 9.0f);

    std::cout << "ex03 tests passed!" << std::endl;
    return 0;
}
