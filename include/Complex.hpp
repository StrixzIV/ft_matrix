#ifndef COMPLEX_HPP
#define COMPLEX_HPP

#include <iostream>
#include <cmath>
#include "MathUtils.hpp"

struct Complex {

    float real;
    float imag;

    Complex(float r = 0, float i = 0);
    
    Complex operator+(const Complex& other) const;
    Complex operator-(const Complex& other) const;
    Complex operator*(const Complex& other) const;
    Complex operator/(const Complex& other) const;
    
    Complex& operator+=(const Complex& other);
    Complex& operator-=(const Complex& other);
    Complex& operator*=(const Complex& other);
    Complex& operator/=(const Complex& other);
    
    bool operator==(const Complex& other) const;
    bool operator!=(const Complex& other) const;
    bool operator<(const Complex& other) const;
    
    explicit operator float() const;
    
    Complex operator-() const;

};

std::ostream& operator<<(std::ostream& os, const Complex& c);
Complex operator*(float s, const Complex& c);
Complex operator*(const Complex& c, float s);

#include "Complex.tpp"

#endif // COMPLEX_HPP
