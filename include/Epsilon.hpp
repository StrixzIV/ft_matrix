#ifndef EPSILON_HPP
# define EPSILON_HPP

# include "Vector.hpp"
# include "Complex.hpp"

template <typename K>
struct ScalarTraits {
    static constexpr K epsilon = K(1e-6);
};

template <>
struct ScalarTraits<float> {
    static constexpr float epsilon = 1e-5f;
};

template <>
struct ScalarTraits<double> {
    static constexpr double epsilon = 1e-9;
};

template <>
struct ScalarTraits<Complex> {
    static constexpr float epsilon = 1e-5f;
};

#endif
