#ifndef COMPLEX_TPP
#define COMPLEX_TPP

#include "Complex.hpp"

/**
 * @brief Constructs a Complex number.
 * @param r Real part.
 * @param i Imaginary part.
 */
inline Complex::Complex(float r, float i) : real(r), imag(i) {}

/**
 * @brief Adds two Complex numbers.
 * @param other The Complex number to add.
 * @return A new Complex number representing the sum.
 */
inline Complex Complex::operator+(const Complex& other) const {
    return {real + other.real, imag + other.imag};
}

/**
 * @brief Subtracts two Complex numbers.
 * @param other The Complex number to subtract.
 * @return A new Complex number representing the difference.
 */
inline Complex Complex::operator-(const Complex& other) const {
    return {real - other.real, imag - other.imag};
}

/**
 * @brief Multiplies two Complex numbers.
 * @param other The Complex number to multiply with.
 * @return A new Complex number representing the product.
 */
inline Complex Complex::operator*(const Complex& other) const {
    return {real * other.real - imag * other.imag, real * other.imag + imag * other.real};
}

/**
 * @brief Divides two Complex numbers.
 * @param other The Complex number to divide by.
 * @return A new Complex number representing the quotient.
 */
inline Complex Complex::operator/(const Complex& other) const {
    float den = other.real * other.real + other.imag * other.imag;
    return {(real * other.real + imag * other.imag) / den, (imag * other.real - real * other.imag) / den};
}

/**
 * @brief Adds another Complex number to this one in-place.
 * @param other The Complex number to add.
 * @return Reference to this Complex number.
 */
inline Complex& Complex::operator+=(const Complex& other) {
    real += other.real;
    imag += other.imag;
    return *this;
}

/**
 * @brief Subtracts another Complex number from this one in-place.
 * @param other The Complex number to subtract.
 * @return Reference to this Complex number.
 */
inline Complex& Complex::operator-=(const Complex& other) {
    real -= other.real;
    imag -= other.imag;
    return *this;
}

/**
 * @brief Multiplies this Complex number by another one in-place.
 * @param other The Complex number to multiply with.
 * @return Reference to this Complex number.
 */
inline Complex& Complex::operator*=(const Complex& other) {
    float r = real * other.real - imag * other.imag;
    float i = real * other.imag + imag * other.real;
    real = r;
    imag = i;
    return *this;
}

/**
 * @brief Divides this Complex number by another one in-place.
 * @param other The Complex number to divide by.
 * @return Reference to this Complex number.
 */
inline Complex& Complex::operator/=(const Complex& other) {
    float den = other.real * other.real + other.imag * other.imag;
    float r = (real * other.real + imag * other.imag) / den;
    float i = (imag * other.real - real * other.imag) / den;
    real = r;
    imag = i;
    return *this;
}

/**
 * @brief Compares two Complex numbers for equality.
 * @param other The Complex number to compare with.
 * @return True if they are approximately equal, false otherwise.
 */
inline bool Complex::operator==(const Complex& other) const {
    return safe_abs(real - other.real) < 1e-5 && safe_abs(imag - other.imag) < 1e-5;
}

/**
 * @brief Compares two Complex numbers for inequality.
 * @param other The Complex number to compare with.
 * @return True if they are not approximately equal, false otherwise.
 */
inline bool Complex::operator!=(const Complex& other) const {
    return !(*this == other);
}

/**
 * @brief Compares magnitudes of two Complex numbers.
 * @param other The Complex number to compare with.
 * @return True if the magnitude of this is less than the magnitude of other.
 */
inline bool Complex::operator<(const Complex& other) const {
    return (real * real + imag * imag) < (other.real * other.real + other.imag * other.imag);
}

/**
 * @brief Explicitly converts Complex number to its magnitude as a float.
 * @return The magnitude of the Complex number.
 */
inline Complex::operator float() const {
    return std::pow(real * real + imag * imag, 0.5f);
}

/**
 * @brief Negates the Complex number.
 * @return A new Complex number with negated real and imaginary parts.
 */
inline Complex Complex::operator-() const {
    return {-real, -imag};
}

/**
 * @brief Streams the Complex number to an output stream.
 * @param os The output stream.
 * @param c The Complex number to stream.
 * @return Reference to the output stream.
 */
inline std::ostream& operator<<(std::ostream& os, const Complex& c) {
    if (c.imag == 0) return os << c.real;
    os << c.real << (c.imag >= 0 ? "+" : "") << c.imag << "i";
    return os;
}

/**
 * @brief Multiplies a float scalar by a Complex number.
 * @param s The scalar value.
 * @param c The Complex number.
 * @return A new Complex number representing the product.
 */
inline Complex operator*(float s, const Complex& c) {
    return {s * c.real, s * c.imag};
}

/**
 * @brief Multiplies a Complex number by a float scalar.
 * @param c The Complex number.
 * @param s The scalar value.
 * @return A new Complex number representing the product.
 */
inline Complex operator*(const Complex& c, float s) {
    return {s * c.real, s * c.imag};
}

#endif // COMPLEX_TPP
