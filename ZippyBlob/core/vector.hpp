//
// Created by muham on 18.12.2025.
//

#ifndef ZIPPYBLOB_VECTOR_HPP
#define ZIPPYBLOB_VECTOR_HPP

#include <memory>
#include <core/functions.hpp>

namespace zippy {
    template<typename T, size_t N = 8>
    class AlgVec {
    public:
        explicit AlgVec() {
            for (size_t i = 0; i < this->m_size; i++) this->m_data[i] = T();
        }
        ~AlgVec() = default;

        T* ptr()                {return this->m_data;}
        const T* ptr() const    {return this->m_data;}

        void fill(const float value) {
            static_assert(std::is_same_v<T, float>, "AlgVec only supports float for SIMD operations.");
            vec8f ra = broadcast(value);
            store(this->m_data, ra);
        }
        void clear() {
            static_assert(std::is_same_v<T, float>, "AlgVec only supports float for SIMD operations.");
            vec8f ra = zero();
            store(this->m_data, ra);
        }

        [[nodiscard]] size_t size() const {
            return this->m_size;
        }
        [[nodiscard]] bool empty() const {
            return this->m_size == 0;
        }

        AlgVec& operator[](int idx) {
            return this->m_data[idx];
        }
    private:
        alignas(32) T m_data[N];
        size_t m_size = N;
    };
}

#endif //ZIPPYBLOB_VECTOR_HPP