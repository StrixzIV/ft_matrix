#include "../include/Complex.hpp"
#include "../include/Vector.hpp"
#include "../include/Matrix.hpp"
#include <iostream>
#include <cassert>

int main() {
    std::cout << "Testing Complex numbers..." << std::endl;
    Complex c1(1, 2);
    Complex c2(3, 4);
    std::cout << "c1: " << c1 << ", c2: " << c2 << std::endl;
    std::cout << "c1 + c2: " << c1 + c2 << std::endl;
    assert(c1 + c2 == Complex(4, 6));

    std::cout << "Testing Vector<Complex>..." << std::endl;
    Vector<Complex> v1({Complex(1, 0), Complex(0, 1)});
    Vector<Complex> v2({Complex(2, 0), Complex(0, 2)});
    v1.add(v2);
    std::cout << "v1 + v2: " << v1 << std::endl;
    assert(v1 == Vector<Complex>({Complex(3, 0), Complex(0, 3)}));

    std::cout << "Testing Matrix<Complex> multiply..." << std::endl;
    Matrix<Complex> m1({{Complex(1, 0), Complex(0, 1)}, {Complex(0, -1), Complex(1, 0)}});
    Matrix<Complex> m2({{Complex(1, 0), Complex(0, 1)}, {Complex(0, -1), Complex(1, 0)}});
    std::cout << "m1:\n" << m1 << std::endl;
    Matrix<Complex> m3 = m1 * m2;
    std::cout << "m1 * m1:\n" << m3 << std::endl;
    // (1  i) * (1  i) = (1-i^2  i+i) = (2  2i)
    // (-i 1)   (-i 1)   (-i-i -i^2+1)  (-2i 2)
    assert(m3 == Matrix<Complex>({{Complex(2, 0), Complex(0, 2)}, {Complex(0, -2), Complex(2, 0)}}));

    std::cout << "Testing Dot Product with Complex..." << std::endl;
    Vector<Complex> u({Complex(1, 1), Complex(1, -1)});
    Vector<Complex> v({Complex(1, -1), Complex(1, 1)});
    Complex dot = u.dot(v);
    std::cout << "u.dot(v): " << dot << std::endl;
    // (1+i)(1-i) + (1-i)(1+i) = (1+1) + (1+1) = 4
    assert(dot == Complex(4, 0));

    std::cout << "All ex15 tests passed!" << std::endl;
    return 0;
}
