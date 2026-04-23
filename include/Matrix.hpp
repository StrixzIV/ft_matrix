#ifndef MATRIX_HPP
#define MATRIX_HPP

#include "Vector.hpp"
#include <utility>

template <ScalarType K>
class Matrix {
public:

    std::size_t rows;
    std::size_t cols;
    std::vector<K> data;

    Matrix();
    Matrix(std::size_t r, std::size_t c);
    Matrix(std::initializer_list<std::initializer_list<K>> list);

    std::pair<std::size_t, std::size_t> shape() const;
    bool is_square() const;

    K& operator()(std::size_t r, std::size_t c);
    const K& operator()(std::size_t r, std::size_t c) const;

    void scl(K scalar);
    void add(const Matrix<K>& m);
    void sub(const Matrix<K>& m);

    Vector<K> mul_vec(const Vector<K>& v) const;
    Matrix<K> mul_mat(const Matrix<K>& m) const;

    K trace() const;
    K determinant() const;
    std::size_t rank() const;

    Matrix<K> transpose() const;

    Matrix<K> inverse() const;
    Matrix<K> row_echelon() const;

    bool operator==(const Matrix<K>& other) const;
    bool operator!=(const Matrix<K>& other) const;

};

template <ScalarType K>
std::ostream& operator<<(std::ostream& os, const Matrix<K>& m);

template <ScalarType K>
Matrix<K> operator+(Matrix<K> lhs, const Matrix<K>& rhs);

template <ScalarType K>
Matrix<K> operator-(Matrix<K> lhs, const Matrix<K>& rhs);

template <ScalarType K>
Matrix<K> operator*(Matrix<K> m, K scalar);

template <ScalarType K>
Matrix<K> operator*(K scalar, Matrix<K> m);

template <ScalarType K>
Vector<K> operator*(const Matrix<K>& m, const Vector<K>& v);

template <ScalarType K>
Matrix<K> operator*(const Matrix<K>& m1, const Matrix<K>& m2);

template <ScalarType K>
Matrix<K> projection(float fov, float ratio, float near, float far);

#include "Matrix.tpp"

#endif // MATRIX_HPP
