#include "../include/Matrix.hpp"
#include <iostream>

int main() {
    float fov = 1.22173f; // 70 degrees
    float ratio = 1.33333f; // 4:3
    float near = 0.1f;
    float far = 100.0f;

    Matrix<float> p = projection<float>(fov, ratio, near, far);
    std::cout << p << std::endl;
    
    // Check internal data order (should be column-major)
    std::cout << "Internal data:" << std::endl;
    for (size_t i = 0; i < p.data.size(); ++i) {
        std::cout << p.data[i] << " ";
        if ((i + 1) % 4 == 0) std::cout << std::endl;
    }

    return 0;
}
