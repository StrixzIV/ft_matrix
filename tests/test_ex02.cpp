#include "../include/Vector.hpp"
#include <iostream>
#include <cassert>

int main() {
    std::cout << lerp(0.0f, 1.0f, 0.0f) << std::endl;
    assert(lerp(0.0f, 1.0f, 0.0f) == 0.0f);
    std::cout << lerp(0.0f, 1.0f, 1.0f) << std::endl;
    assert(lerp(0.0f, 1.0f, 1.0f) == 1.0f);
    std::cout << lerp(0.0f, 1.0f, 0.5f) << std::endl;
    assert(lerp(0.0f, 1.0f, 0.5f) == 0.5f);
    std::cout << lerp(21.0f, 42.0f, 0.3f) << std::endl;
    assert(safe_abs(lerp(21.0f, 42.0f, 0.3f) - 27.3f) < 1e-5);

    Vector<float> v1({2.0f, 1.0f});
    Vector<float> v2({4.0f, 2.0f});
    std::cout << lerp(v1, v2, 0.3f) << std::endl;
    assert(lerp(v1, v2, 0.3f) == Vector<float>({2.6f, 1.3f}));

    std::cout << "ex02 tests passed!" << std::endl;
    return 0;
}
