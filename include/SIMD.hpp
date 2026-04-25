#ifndef SIMD_HPP
#define SIMD_HPP

#include <cstddef>

#if defined(__x86_64__) || defined(_M_X64)

    #include <immintrin.h>
    constexpr std::size_t SIMD_FLOAT_STEP = 8; // 256-bit AVX2
    
    inline void simd_add_float(float* dst, const float* a, const float* b) {
        __m256 va = _mm256_loadu_ps(a);
        __m256 vb = _mm256_loadu_ps(b);
        _mm256_storeu_ps(dst, _mm256_add_ps(va, vb));
    }

    inline void simd_sub_float(float* dst, const float* a, const float* b) {
        __m256 va = _mm256_loadu_ps(a);
        __m256 vb = _mm256_loadu_ps(b);
        _mm256_storeu_ps(dst, _mm256_sub_ps(va, vb));
    }
    
    inline void simd_scl_float(float* dst, const float* a, float scalar) {
        __m256 va = _mm256_loadu_ps(a);
        __m256 vs = _mm256_set1_ps(scalar);
        _mm256_storeu_ps(dst, _mm256_mul_ps(va, vs));
    }

#elif defined(__aarch64__) || defined(_M_ARM64)

    #include <arm_neon.h>
    constexpr std::size_t SIMD_FLOAT_STEP = 4; // 128-bit NEON
    
    inline void simd_add_float(float* dst, const float* a, const float* b) {
        vst1q_f32(dst, vaddq_f32(vld1q_f32(a), vld1q_f32(b)));
    }
    
    inline void simd_sub_float(float* dst, const float* a, const float* b) {
        vst1q_f32(dst, vsubq_f32(vld1q_f32(a), vld1q_f32(b)));
    }

    inline void simd_scl_float(float* dst, const float* a, float scalar) {
        vst1q_f32(dst, vmulq_f32(vld1q_f32(a), vdupq_n_f32(scalar)));
    }

#else
    // Fallback if compilation disables or lacks SIMD entirely
    constexpr std::size_t SIMD_FLOAT_STEP = 1;
    inline void simd_add_float(float* dst, const float* a, const float* b) { *dst = *a + *b; }
    inline void simd_sub_float(float* dst, const float* a, const float* b) { *dst = *a - *b; }
    inline void simd_scl_float(float* dst, const float* a, float scalar) { *dst = *a * scalar; }
#endif

#endif // SIMD_HPP
