#ifndef VECTOR_HPP
# define VECTOR_HPP

# include <vector>
# include <iostream>
# include <concepts>
# include <type_traits>
# include <stdexcept>
# include <cmath>

# include "MathUtils.hpp"
# include "SIMD.hpp"

template <typename T>
concept ScalarType = requires(T a, T b) {
    { a + b } -> std::convertible_to<T>;
    { a - b } -> std::convertible_to<T>;
    { a * b } -> std::convertible_to<T>;
    { a / b } -> std::convertible_to<T>;
    { a += b } -> std::same_as<T&>;
    { a -= b } -> std::same_as<T&>;
    { a *= b } -> std::same_as<T&>;
    { a /= b } -> std::same_as<T&>;
    { T(0) };
    { T(1) };
    { a < b } -> std::convertible_to<bool>;
};

template <ScalarType K>
class Vector {
public:
    std::vector<K> data;

    Vector() = default;
    explicit Vector(std::size_t size);
    Vector(std::initializer_list<K> list);
    explicit Vector(const std::vector<K>& v);

    std::size_t size() const;

    void add(const Vector<K>& v);
    void sub(const Vector<K>& v);
    void scl(K scalar);
    K dot(const Vector<K>& v) const;
    float norm_1() const;
    float norm() const;
    float norm_inf() const;

    K& operator[](std::size_t i);
    const K& operator[](std::size_t i) const;

    bool operator==(const Vector<K>& other) const;
    bool operator!=(const Vector<K>& other) const;
};

template <ScalarType K>
Vector<K> linear_combination(const std::vector<Vector<K>>& vectors, const std::vector<K>& scalars);

template <typename T>
T lerp(const T& u, const T& v, float t);

template <ScalarType K>
Vector<K> lerp(const Vector<K>& u, const Vector<K>& v, float t);

template <ScalarType K>
float angle_cos(const Vector<K>& u, const Vector<K>& v);

template <ScalarType K>
Vector<K> cross_product(const Vector<K>& u, const Vector<K>& v);

template <ScalarType K>
std::ostream& operator<<(std::ostream& os, const Vector<K>& v);

template <ScalarType K>
Vector<K> operator+(Vector<K> lhs, const Vector<K>& rhs);

template <ScalarType K>
Vector<K> operator-(Vector<K> lhs, const Vector<K>& rhs);

template <ScalarType K>
Vector<K> operator*(Vector<K> v, K scalar);

template <ScalarType K>
Vector<K> operator*(K scalar, Vector<K> v);

template <ScalarType K>
K operator*(const Vector<K>& u, const Vector<K>& v);

# include "Vector.tpp"

#endif // VECTOR_HPP
