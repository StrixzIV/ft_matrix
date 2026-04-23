#ifndef VECTOR_TPP
#define VECTOR_TPP

#include "Vector.hpp"

/**
 * @brief Constructs a Vector of a given size initialized to zero.
 * @param size The size of the vector.
 */
template <ScalarType K>
Vector<K>::Vector(std::size_t size) : data(size, K(0)) {}

/**
 * @brief Constructs a Vector from an initializer list.
 * @param list Initializer list of elements.
 */
template <ScalarType K>
Vector<K>::Vector(std::initializer_list<K> list) : data(list) {}

/**
 * @brief Constructs a Vector from a std::vector.
 * @param v The input vector.
 */
template <ScalarType K>
Vector<K>::Vector(const std::vector<K>& v) : data(v) {}

/**
 * @brief Gets the size of the vector.
 * @return The number of elements in the vector.
 */
template <ScalarType K>
std::size_t Vector<K>::size() const { return data.size(); }

/**
 * @brief Adds another vector to this one in-place.
 * @param v The vector to add.
 * @throws std::invalid_argument if vector sizes do not match.
 */
template <ScalarType K>
void Vector<K>::add(const Vector<K>& v) {
    if (data.size() != v.data.size()) {
        throw std::invalid_argument("Vector sizes must match for addition.");
    }
    if constexpr (std::is_same_v<K, float>) {
        size_t i = 0;
        for (; i + 7 < data.size(); i += 8) {
            __m256 a = _mm256_loadu_ps(&data[i]);
            __m256 b = _mm256_loadu_ps(&v.data[i]);
            __m256 res = _mm256_add_ps(a, b);
            _mm256_storeu_ps(&data[i], res);
        }
        for (; i < data.size(); ++i) {
            data[i] += v.data[i];
        }
    } else {
        for (std::size_t i = 0; i < data.size(); ++i) {
            data[i] += v.data[i];
        }
    }
}

/**
 * @brief Subtracts another vector from this one in-place.
 * @param v The vector to subtract.
 * @throws std::invalid_argument if vector sizes do not match.
 */
template <ScalarType K>
void Vector<K>::sub(const Vector<K>& v) {
    if (data.size() != v.data.size()) {
        throw std::invalid_argument("Vector sizes must match for subtraction.");
    }
    if constexpr (std::is_same_v<K, float>) {
        size_t i = 0;
        for (; i + 7 < data.size(); i += 8) {
            __m256 a = _mm256_loadu_ps(&data[i]);
            __m256 b = _mm256_loadu_ps(&v.data[i]);
            __m256 res = _mm256_sub_ps(a, b);
            _mm256_storeu_ps(&data[i], res);
        }
        for (; i < data.size(); ++i) {
            data[i] -= v.data[i];
        }
    } else {
        for (std::size_t i = 0; i < data.size(); ++i) {
            data[i] -= v.data[i];
        }
    }
}

/**
 * @brief Scales this vector by a scalar value in-place.
 * @param scalar The scalar value to multiply with.
 */
template <ScalarType K>
void Vector<K>::scl(K scalar) {
    if constexpr (std::is_same_v<K, float>) {
        size_t i = 0;
        __m256 s = _mm256_set1_ps(scalar);
        for (; i + 7 < data.size(); i += 8) {
            __m256 a = _mm256_loadu_ps(&data[i]);
            __m256 res = _mm256_mul_ps(a, s);
            _mm256_storeu_ps(&data[i], res);
        }
        for (; i < data.size(); ++i) {
            data[i] *= scalar;
        }
    } else {
        for (std::size_t i = 0; i < data.size(); ++i) {
            data[i] *= scalar;
        }
    }
}

/**
 * @brief Computes the dot product of this vector and another.
 * @param v The other vector.
 * @return The scalar dot product.
 * @throws std::invalid_argument if vector sizes do not match.
 */
template <ScalarType K>
K Vector<K>::dot(const Vector<K>& v) const {
    if (data.size() != v.data.size()) throw std::invalid_argument("Vector sizes must match for dot product");
    K res = K(0);
    for (std::size_t i = 0; i < data.size(); ++i) {
        if constexpr (std::is_floating_point_v<K>) {
            res = std::fma(data[i], v.data[i], res);
        } else {
            res += data[i] * v.data[i];
        }
    }
    return res;
}

/**
 * @brief Computes the L1 norm (Manhattan distance) of the vector.
 * @return The L1 norm.
 */
template <ScalarType K>
float Vector<K>::norm_1() const {
    float res = 0;
    for (const auto& x : data) {
        float val = static_cast<float>(x);
        res += (val < 0 ? -val : val);
    }
    return res;
}

/**
 * @brief Computes the L2 norm (Euclidean norm) of the vector.
 * @return The L2 norm.
 */
template <ScalarType K>
float Vector<K>::norm() const {
    float res = 0;
    for (const auto& x : data) {
        float val = static_cast<float>(x);
        res += val * val;
    }
    return std::pow(res, 0.5f);
}

/**
 * @brief Computes the L-infinity norm (maximum absolute value) of the vector.
 * @return The L-infinity norm.
 */
template <ScalarType K>
float Vector<K>::norm_inf() const {
    float res = 0;
    bool first = true;
    for (const auto& x : data) {
        float val = static_cast<float>(x);
        float a = (val < 0 ? -val : val);
        if (first || a > res) {
            res = a;
            first = false;
        }
    }
    return res;
}

/**
 * @brief Accesses an element of the vector.
 * @param i The index of the element.
 * @return Reference to the element at index i.
 */
template <ScalarType K>
K& Vector<K>::operator[](std::size_t i) { return data[i]; }

/**
 * @brief Accesses an element of the vector (const version).
 * @param i The index of the element.
 * @return Const reference to the element at index i.
 */
template <ScalarType K>
const K& Vector<K>::operator[](std::size_t i) const { return data[i]; }

/**
 * @brief Compares two vectors for equality.
 * @param other The vector to compare with.
 * @return True if they are identical, false otherwise.
 */
template <ScalarType K>
bool Vector<K>::operator==(const Vector<K>& other) const {
    if (data.size() != other.data.size()) return false;
    for (std::size_t i = 0; i < data.size(); ++i) {
        if (data[i] != other.data[i]) return false;
    }
    return true;
}

/**
 * @brief Compares two vectors for inequality.
 * @param other The vector to compare with.
 * @return True if they are not identical, false otherwise.
 */
template <ScalarType K>
bool Vector<K>::operator!=(const Vector<K>& other) const {
    return !(*this == other);
}

/**
 * @brief Computes a linear combination of vectors.
 * @param vectors List of vectors.
 * @param scalars List of scalar coefficients.
 * @return The resulting vector.
 * @throws std::invalid_argument if inputs are invalid or sizes mismatch.
 */
template <ScalarType K>
Vector<K> linear_combination(const std::vector<Vector<K>>& vectors, const std::vector<K>& scalars) {
    if (vectors.empty() || vectors.size() != scalars.size()) {
        throw std::invalid_argument("Vectors and scalars must have the same non-zero size");
    }
    std::size_t n = vectors[0].size();
    for (const auto& v : vectors) {
        if (v.size() != n) throw std::invalid_argument("All vectors must have the same size");
    }

    Vector<K> result(n);
    for (std::size_t j = 0; j < vectors.size(); ++j) {
        for (std::size_t i = 0; i < n; ++i) {
            if constexpr (std::is_floating_point_v<K>) {
                result[i] = std::fma(vectors[j][i], scalars[j], result[i]);
            } else {
                result[i] += vectors[j][i] * scalars[j];
            }
        }
    }
    return result;
}

/**
 * @brief Performs linear interpolation between two values.
 * @param u Starting value.
 * @param v Ending value.
 * @param t Interpolation factor [0, 1].
 * @return The interpolated value.
 */
template <typename T>
T lerp(const T& u, const T& v, float t) {
    if constexpr (std::is_floating_point_v<T>) {
        return std::fma(t, static_cast<float>(v) - static_cast<float>(u), static_cast<float>(u));
    } else {
        return u + (v - u) * t;
    }
}

/**
 * @brief Performs linear interpolation between two vectors.
 * @param u Starting vector.
 * @param v Ending vector.
 * @param t Interpolation factor [0, 1].
 * @return The interpolated vector.
 * @throws std::invalid_argument if vector sizes do not match.
 */
template <ScalarType K>
Vector<K> lerp(const Vector<K>& u, const Vector<K>& v, float t) {
    if (u.size() != v.size()) throw std::invalid_argument("Vector sizes must match for lerp");
    Vector<K> result(u.size());
    for (std::size_t i = 0; i < u.size(); ++i) {
        result[i] = lerp(u[i], v[i], t);
    }
    return result;
}

/**
 * @brief Computes the cosine of the angle between two vectors.
 * @param u First vector.
 * @param v Second vector.
 * @return The cosine of the angle.
 */
template <ScalarType K>
float angle_cos(const Vector<K>& u, const Vector<K>& v) {
    float n_u = u.norm();
    float n_v = v.norm();
    if (n_u == 0 || n_v == 0) return 0;
    return static_cast<float>(u.dot(v)) / (n_u * n_v);
}

/**
 * @brief Computes the cross product of two 3D vectors.
 * @param u First 3D vector.
 * @param v Second 3D vector.
 * @return The 3D vector resulting from the cross product.
 * @throws std::invalid_argument if vectors are not 3D.
 */
template <ScalarType K>
Vector<K> cross_product(const Vector<K>& u, const Vector<K>& v) {
    if (u.size() != 3 || v.size() != 3) throw std::invalid_argument("Cross product is only defined for 3D vectors");
    return Vector<K>({
        u[1] * v[2] - u[2] * v[1],
        u[2] * v[0] - u[0] * v[2],
        u[0] * v[1] - u[1] * v[0]
    });
}

/**
 * @brief Streams the vector to an output stream.
 * @param os The output stream.
 * @param v The vector.
 * @return Reference to the output stream.
 */
template <ScalarType K>
std::ostream& operator<<(std::ostream& os, const Vector<K>& v) {
    os << "[";
    for (std::size_t i = 0; i < v.data.size(); ++i) {
        os << v.data[i] << (i == v.data.size() - 1 ? "" : ", ");
    }
    os << "]";
    return os;
}

/**
 * @brief Adds two vectors.
 * @param lhs Left-hand side vector.
 * @param rhs Right-hand side vector.
 * @return A new vector representing the sum.
 */
template <ScalarType K>
Vector<K> operator+(Vector<K> lhs, const Vector<K>& rhs) {
    lhs.add(rhs);
    return lhs;
}

/**
 * @brief Subtracts two vectors.
 * @param lhs Left-hand side vector.
 * @param rhs Right-hand side vector.
 * @return A new vector representing the difference.
 */
template <ScalarType K>
Vector<K> operator-(Vector<K> lhs, const Vector<K>& rhs) {
    lhs.sub(rhs);
    return lhs;
}

/**
 * @brief Multiplies a vector by a scalar.
 * @param v The vector.
 * @param scalar The scalar.
 * @return A new vector representing the product.
 */
template <ScalarType K>
Vector<K> operator*(Vector<K> v, K scalar) {
    v.scl(scalar);
    return v;
}

/**
 * @brief Multiplies a scalar by a vector.
 * @param scalar The scalar.
 * @param v The vector.
 * @return A new vector representing the product.
 */
template <ScalarType K>
Vector<K> operator*(K scalar, Vector<K> v) {
    v.scl(scalar);
    return v;
}

/**
 * @brief Computes the dot product of two vectors using the * operator.
 * @param u First vector.
 * @param v Second vector.
 * @return The scalar dot product.
 */
template <ScalarType K>
K operator*(const Vector<K>& u, const Vector<K>& v) {
    return u.dot(v);
}

#endif // VECTOR_TPP
