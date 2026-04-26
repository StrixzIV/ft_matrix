#ifndef MATH_UTILS_HPP
#define MATH_UTILS_HPP

template <typename T>
constexpr T safe_abs(T x) {
    return x < T(0) ? -x : x;
}

#endif // MATH_UTILS_HPP
