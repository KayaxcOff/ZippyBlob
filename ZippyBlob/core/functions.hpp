//
// Created by muham on 18.12.2025.
//

#ifndef ZIPPYBLOB_FUNCTIONS_HPP
#define ZIPPYBLOB_FUNCTIONS_HPP

#include <core/params.hpp>

namespace zippy {
    inline vec8f load(const float* ptr) {
        return _mm256_load_ps(ptr);
    }
    inline vec8f load_u(const float* ptr) {
        return _mm256_loadu_ps(ptr);
    }

    inline void store(float* ptr, const vec8f& vec) {
        _mm256_store_ps(ptr, vec);
    }
    inline void store_u(float* ptr, const vec8f& vec) {
        _mm256_storeu_ps(ptr, vec);
    }

    inline vec8f add(const vec8f& a, const vec8f& b) {
        return _mm256_add_ps(a, b);
    }
    inline vec8f sub(const vec8f& a, const vec8f& b) {
        return _mm256_sub_ps(a, b);
    }
    inline vec8f mul(const vec8f& a, const vec8f& b) {
        return _mm256_mul_ps(a, b);
    }
    inline vec8f div(const vec8f& a, const vec8f& b) {
        return _mm256_div_ps(a, b);
    }

    inline vec8f broadcast(const float ptr) {
        return _mm256_set1_ps(ptr);
    }
    inline vec8f zero() {
        return _mm256_setzero_ps();
    }

    inline void adjust_brightness(vec8f& color, const vec8f& brightness) {
        vec8f col = add(color, brightness);
        col = _mm256_min_ps(col, broadcast(1.0f));
        col = _mm256_max_ps(col, zero());
        color = col;
    }

}

#endif //ZIPPYBLOB_FUNCTIONS_HPP