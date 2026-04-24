#ifndef MATRIX_TPP
#define MATRIX_TPP

#include "Matrix.hpp"
#include "Epsilon.hpp"

/**
 * @brief Default constructor. Initializes an empty matrix.
 */
template <ScalarType K>
Matrix<K>::Matrix() : rows(0), cols(0) {}

/**
 * @brief Constructs a Matrix of given dimensions initialized to zero.
 * @param r Number of rows.
 * @param c Number of columns.
 */
template <ScalarType K>
Matrix<K>::Matrix(std::size_t r, std::size_t c) : rows(r), cols(c), data(r * c, K(0)) {}

/**
 * @brief Constructs a Matrix from an initializer list of rows.
 * @param list Initializer list of initializer lists of elements.
 * @throws std::invalid_argument if row sizes are inconsistent.
 */
template <ScalarType K>
Matrix<K>::Matrix(std::initializer_list<std::initializer_list<K>> list) {
    rows = list.size();
    cols = rows > 0 ? list.begin()->size() : 0;
    data.reserve(rows * cols);
    for (auto& row_list : list) {
        if (row_list.size() != cols) throw std::invalid_argument("All rows must have same size");
        for (auto& val : row_list) {
            data.push_back(val);
        }
    }
}

/**
 * @brief Gets the shape of the matrix.
 * @return A pair containing {rows, cols}.
 */
template <ScalarType K>
std::pair<std::size_t, std::size_t> Matrix<K>::shape() const { return {rows, cols}; }

/**
 * @brief Checks if the matrix is square.
 * @return True if rows == cols, false otherwise.
 */
template <ScalarType K>
bool Matrix<K>::is_square() const { return rows == cols; }

/**
 * @brief Accesses an element of the matrix.
 * @param r Row index.
 * @param c Column index.
 * @return Reference to the element at (r, c).
 */
template <ScalarType K>
K& Matrix<K>::operator()(std::size_t r, std::size_t c) {
    return data[r * cols + c];
}

/**
 * @brief Accesses an element of the matrix (const version).
 * @param r Row index.
 * @param c Column index.
 * @return Const reference to the element at (r, c).
 */
template <ScalarType K>
const K& Matrix<K>::operator()(std::size_t r, std::size_t c) const {
    return data[r * cols + c];
}

/**
 * @brief Adds another matrix to this one in-place.
 * @param m The matrix to add.
 * @throws std::invalid_argument if shapes do not match.
 */
template <ScalarType K>
void Matrix<K>::add(const Matrix<K>& m) {
    if (rows != m.rows || cols != m.cols) throw std::invalid_argument("Matrix shapes must match");
    if constexpr (std::is_same_v<K, float>) {
        size_t i = 0;
        for (; i + 7 < data.size(); i += 8) {
            __m256 a = _mm256_loadu_ps(&data[i]);
            __m256 b = _mm256_loadu_ps(&m.data[i]);
            __m256 res = _mm256_add_ps(a, b);
            _mm256_storeu_ps(&data[i], res);
        }
        for (; i < data.size(); ++i) data[i] += m.data[i];
    } else {
        for (std::size_t i = 0; i < data.size(); ++i) data[i] += m.data[i];
    }
}

/**
 * @brief Subtracts another matrix from this one in-place.
 * @param m The matrix to subtract.
 * @throws std::invalid_argument if shapes do not match.
 */
template <ScalarType K>
void Matrix<K>::sub(const Matrix<K>& m) {
    if (rows != m.rows || cols != m.cols) throw std::invalid_argument("Matrix shapes must match");
    if constexpr (std::is_same_v<K, float>) {
        size_t i = 0;
        for (; i + 7 < data.size(); i += 8) {
            __m256 a = _mm256_loadu_ps(&data[i]);
            __m256 b = _mm256_loadu_ps(&m.data[i]);
            __m256 res = _mm256_sub_ps(a, b);
            _mm256_storeu_ps(&data[i], res);
        }
        for (; i < data.size(); ++i) data[i] -= m.data[i];
    } else {
        for (std::size_t i = 0; i < data.size(); ++i) data[i] -= m.data[i];
    }
}

/**
 * @brief Scales this matrix by a scalar value in-place.
 * @param scalar The scalar value to multiply with.
 */
template <ScalarType K>
void Matrix<K>::scl(K scalar) {
    if constexpr (std::is_same_v<K, float>) {
        size_t i = 0;
        __m256 s = _mm256_set1_ps(scalar);
        for (; i + 7 < data.size(); i += 8) {
            __m256 a = _mm256_loadu_ps(&data[i]);
            __m256 res = _mm256_mul_ps(a, s);
            _mm256_storeu_ps(&data[i], res);
        }
        for (; i < data.size(); ++i) data[i] *= scalar;
    } else {
        for (std::size_t i = 0; i < data.size(); ++i) data[i] *= scalar;
    }
}

/**
 * @brief Multiplies this matrix by a vector.
 * @param v The vector.
 * @return The resulting vector.
 * @throws std::invalid_argument if dimensions are incompatible.
 */
template <ScalarType K>
Vector<K> Matrix<K>::mul_vec(const Vector<K>& v) const {
    if (cols != v.size()) throw std::invalid_argument("Matrix cols must match vector size");
    Vector<K> res(rows);
    for (std::size_t i = 0; i < rows; ++i) {
        K sum = K(0);
        for (std::size_t j = 0; j < cols; ++j) {
            if constexpr (std::is_floating_point_v<K>) {
                sum = std::fma((*this)(i, j), v[j], sum);
            } else {
                sum += (*this)(i, j) * v[j];
            }
        }
        res[i] = sum;
    }
    return res;
}

/**
 * @brief Multiplies this matrix by another matrix.
 * @param m The other matrix.
 * @return The resulting matrix.
 * @throws std::invalid_argument if dimensions are incompatible.
 */
template <ScalarType K>
Matrix<K> Matrix<K>::mul_mat(const Matrix<K>& m) const {
    if (cols != m.rows) throw std::invalid_argument("Matrix A cols must match Matrix B rows");
    Matrix<K> res(rows, m.cols);
    for (std::size_t i = 0; i < rows; ++i) {
        for (std::size_t k = 0; k < cols; ++k) {
            K r = (*this)(i, k);
            for (std::size_t j = 0; j < m.cols; ++j) {
                if constexpr (std::is_floating_point_v<K>) {
                    res(i, j) = std::fma(r, m(k, j), res(i, j));
                } else {
                    res(i, j) += r * m(k, j);
                }
            }
        }
    }
    return res;
}

/**
 * @brief Computes the trace of the matrix.
 * @return The sum of the main diagonal elements.
 * @throws std::invalid_argument if the matrix is not square.
 */
template <ScalarType K>
K Matrix<K>::trace() const {
    if (!is_square()) throw std::invalid_argument("Trace is only defined for square matrices");
    K res = K(0);
    for (std::size_t i = 0; i < rows; ++i) {
        res += (*this)(i, i);
    }
    return res;
}

/**
 * @brief Computes the transpose of the matrix.
 * @return A new matrix representing the transpose.
 */
template <ScalarType K>
Matrix<K> Matrix<K>::transpose() const {
    Matrix<K> res(cols, rows);
    for (std::size_t i = 0; i < rows; ++i) {
        for (std::size_t j = 0; j < cols; ++j) {
            res(j, i) = (*this)(i, j);
        }
    }
    return res;
}

/**
 * @brief Computes the row-echelon form (reduced) of the matrix.
 * @return A new matrix in row-echelon form.
 */
template <ScalarType K>
Matrix<K> Matrix<K>::row_echelon() const {
    Matrix<K> res = *this;
    std::size_t pivot_row = 0;
    for (std::size_t j = 0; j < res.cols && pivot_row < res.rows; ++j) {
        std::size_t i_max = pivot_row;
        for (std::size_t i = pivot_row + 1; i < res.rows; ++i) {
            if (std::abs(static_cast<float>(res(i, j))) > std::abs(static_cast<float>(res(i_max, j)))) {
                i_max = i;
            }
        }
        if (std::abs(static_cast<float>(res(i_max, j))) < 1e-9) continue;

        for (std::size_t k = 0; k < res.cols; ++k) {
            std::swap(res(pivot_row, k), res(i_max, k));
        }

        K pivot_val = res(pivot_row, j);
        for (std::size_t k = j; k < res.cols; ++k) {
            res(pivot_row, k) /= pivot_val;
        }

        for (std::size_t i = 0; i < res.rows; ++i) {
            if (i != pivot_row) {
                K factor = res(i, j);
                for (std::size_t k = j; k < res.cols; ++k) {
                    if constexpr (std::is_floating_point_v<K>) {
                        res(i, k) = std::fma(-factor, res(pivot_row, k), res(i, k));
                    } else {
                        res(i, k) -= factor * res(pivot_row, k);
                    }
                }
            }
        }
        pivot_row++;
    }
    return res;
}

/**
 * @brief Computes the determinant of the matrix.
 * @return The determinant value.
 * @throws std::invalid_argument if the matrix is not square.
 */
template <ScalarType K>
K Matrix<K>::determinant() const {
    if (!is_square()) throw std::invalid_argument("Determinant is only defined for square matrices");
    if (rows == 0) return K(1);
    
    Matrix<K> res = *this;
    K det = K(1);
    std::size_t pivot_row = 0;
    for (std::size_t j = 0; j < res.cols && pivot_row < res.rows; ++j) {
        std::size_t i_max = pivot_row;
        for (std::size_t i = pivot_row + 1; i < res.rows; ++i) {
            if (std::abs(static_cast<float>(res(i, j))) > std::abs(static_cast<float>(res(i_max, j)))) {
                i_max = i;
            }
        }
        if (std::abs(static_cast<float>(res(i_max, j))) < 1e-9) return K(0);

        if (i_max != pivot_row) {
            for (std::size_t k = 0; k < res.cols; ++k) {
                std::swap(res(pivot_row, k), res(i_max, k));
            }
            det *= K(-1);
        }

        K pivot_val = res(pivot_row, j);
        det *= pivot_val;
        for (std::size_t k = j; k < res.cols; ++k) {
            res(pivot_row, k) /= pivot_val;
        }

        for (std::size_t i = pivot_row + 1; i < res.rows; ++i) {
            K factor = res(i, j);
            for (std::size_t k = j; k < res.cols; ++k) {
                if constexpr (std::is_floating_point_v<K>) {
                    res(i, k) = std::fma(-factor, res(pivot_row, k), res(i, k));
                } else {
                    res(i, k) -= factor * res(pivot_row, k);
                }
            }
        }
        pivot_row++;
    }
    return det;
}

/**
 * @brief Computes the inverse of the matrix.
 * @return A new matrix representing the inverse.
 * @throws std::invalid_argument if the matrix is not square.
 * @throws std::runtime_error if the matrix is singular (not invertible).
 */
template <ScalarType K>
Matrix<K> Matrix<K>::inverse() const {
    if (!is_square()) throw std::invalid_argument("Only square matrices can be inverted");
    std::size_t n = rows;
    Matrix<K> combined(n, 2 * n);
    for (std::size_t i = 0; i < n; ++i) {
        for (std::size_t j = 0; j < n; ++j) {
            combined(i, j) = (*this)(i, j);
        }
        combined(i, n + i) = K(1);
    }

    std::size_t pivot_row = 0;
    for (std::size_t j = 0; j < n; ++j) {
        std::size_t i_max = pivot_row;
        for (std::size_t i = pivot_row + 1; i < n; ++i) {
            if (std::abs(static_cast<float>(combined(i, j))) > std::abs(static_cast<float>(combined(i_max, j)))) {
                i_max = i;
            }
        }
        if (std::abs(static_cast<float>(combined(i_max, j))) < 1e-9) throw std::runtime_error("Matrix is singular");

        for (std::size_t k = 0; k < 2 * n; ++k) {
            std::swap(combined(pivot_row, k), combined(i_max, k));
        }

        K pivot_val = combined(pivot_row, j);
        for (std::size_t k = j; k < 2 * n; ++k) {
            combined(pivot_row, k) /= pivot_val;
        }

        for (std::size_t i = 0; i < n; ++i) {
            if (i != pivot_row) {
                K factor = combined(i, j);
                for (std::size_t k = j; k < 2 * n; ++k) {
                    if constexpr (std::is_floating_point_v<K>) {
                        combined(i, k) = std::fma(-factor, combined(pivot_row, k), combined(i, k));
                    } else {
                        combined(i, k) -= factor * combined(pivot_row, k);
                    }
                }
            }
        }
        pivot_row++;
    }

    Matrix<K> res(n, n);
    for (std::size_t i = 0; i < n; ++i) {
        for (std::size_t j = 0; j < n; ++j) {
            res(i, j) = combined(i, n + j);
        }
    }
    return res;
}

/**
 * @brief Computes the rank of the matrix.
 * @return The rank of the matrix.
 */
template <ScalarType K>
std::size_t Matrix<K>::rank() const {
    Matrix<K> re = row_echelon();
    std::size_t r = 0;
    for (std::size_t i = 0; i < re.rows; ++i) {
        bool non_zero = false;
        for (std::size_t j = 0; j < re.cols; ++j) {
            if (std::abs(static_cast<float>(re(i, j))) > 1e-9) {
                non_zero = true;
                break;
            }
        }
        if (non_zero) r++;
    }
    return r;
}

/**
 * @brief Compares two matrices for equality.
 * @param other The matrix to compare with.
 * @return True if they are approximately equal, false otherwise.
 */
template <ScalarType K>
bool Matrix<K>::operator==(const Matrix<K>& other) const {

    if (rows != other.rows || cols != other.cols) return false;

    for (std::size_t i = 0; i < data.size(); ++i) {

        if constexpr (std::is_floating_point_v<K>) {
            if (std::abs(data[i] - other.data[i]) > ScalarTraits<K>::epsilon) {
                return false;
            }
        }

        else if (data[i] != other.data[i]) {
            return false;
        }

    }
    
    return true;

}

/**
 * @brief Compares two matrices for inequality.
 * @param other The matrix to compare with.
 * @return True if they are not approximately equal, false otherwise.
 */
template <ScalarType K>
bool Matrix<K>::operator!=(const Matrix<K>& other) const {
    return !(*this == other);
}

/**
 * @brief Streams the matrix to an output stream.
 * @param os The output stream.
 * @param m The matrix.
 * @return Reference to the output stream.
 */
template <ScalarType K>
std::ostream& operator<<(std::ostream& os, const Matrix<K>& m) {
    os << "[";
    for (std::size_t r = 0; r < m.rows; ++r) {
        os << (r == 0 ? "" : "\n ");
        os << "[";
        for (std::size_t c = 0; c < m.cols; ++c) {
            os << m(r, c) << (c == m.cols - 1 ? "" : ", ");
        }
        os << "]";
    }
    os << "]";
    return os;
}

/**
 * @brief Adds two matrices.
 * @param lhs Left-hand side matrix.
 * @param rhs Right-hand side matrix.
 * @return A new matrix representing the sum.
 */
template <ScalarType K>
Matrix<K> operator+(Matrix<K> lhs, const Matrix<K>& rhs) {
    lhs.add(rhs);
    return lhs;
}

/**
 * @brief Subtracts two matrices.
 * @param lhs Left-hand side matrix.
 * @param rhs Right-hand side matrix.
 * @return A new matrix representing the difference.
 */
template <ScalarType K>
Matrix<K> operator-(Matrix<K> lhs, const Matrix<K>& rhs) {
    lhs.sub(rhs);
    return lhs;
}

/**
 * @brief Multiplies a matrix by a scalar.
 * @param m The matrix.
 * @param scalar The scalar.
 * @return A new matrix representing the product.
 */
template <ScalarType K>
Matrix<K> operator*(Matrix<K> m, K scalar) {
    m.scl(scalar);
    return m;
}

/**
 * @brief Multiplies a scalar by a matrix.
 * @param scalar The scalar.
 * @param m The matrix.
 * @return A new matrix representing the product.
 */
template <ScalarType K>
Matrix<K> operator*(K scalar, Matrix<K> m) {
    m.scl(scalar);
    return m;
}

/**
 * @brief Multiplies a matrix by a vector using the * operator.
 * @param m The matrix.
 * @param v The vector.
 * @return The resulting vector.
 */
template <ScalarType K>
Vector<K> operator*(const Matrix<K>& m, const Vector<K>& v) {
    return m.mul_vec(v);
}

/**
 * @brief Multiplies two matrices using the * operator.
 * @param m1 First matrix.
 * @param m2 Second matrix.
 * @return The resulting matrix.
 */
template <ScalarType K>
Matrix<K> operator*(const Matrix<K>& m1, const Matrix<K>& m2) {
    return m1.mul_mat(m2);
}

/**
 * @brief Creates a 4x4 perspective projection matrix.
 * @param fov ScalarType of view in radians.
 * @param ratio Aspect ratio.
 * @param near Near clipping plane distance.
 * @param far Far clipping plane distance.
 * @return A 4x4 projection matrix.
 */
template <ScalarType K>
Matrix<K> projection(float fov, float ratio, float near, float far) {
    Matrix<K> res(4, 4);
    float f = 1.0f / std::tan(fov * 0.5f);
    float range_inv = 1.0f / (near - far);

    res(0, 0) = K(f / ratio);
    res(1, 1) = K(f);
    res(2, 2) = K((far + near) * range_inv);
    res(3, 2) = K(2.0f * far * near * range_inv);
    res(2, 3) = K(-1.0f);
    res(3, 3) = K(0.0f);
    
    return res;
}

#endif // MATRIX_TPP
