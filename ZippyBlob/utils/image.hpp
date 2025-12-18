//
// Created by muham on 18.12.2025.
//

#ifndef ZIPPYBLOB_IMAGE_HPP
#define ZIPPYBLOB_IMAGE_HPP

#include <core/params.hpp>
#include <core/vector.hpp>

#define STB_IMAGE_IMPLEMENTATION
#include <STB/stb_image.h>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <STB/stb_image_write.h>

#include <iostream>
#include <vector>
#include <algorithm>

namespace zippy {
    inline uint8* load_image(const char* filepath, int* width, int* height, int* channels, const int desired_channels) {
        stbi_set_flip_vertically_on_load(1);
        uint8* data = stbi_load(filepath, width, height, channels, desired_channels);
        if (!data) {
            std::cerr << "Failed to load image: " << filepath << std::endl;
            std::exit(1);
        }

        return data;
    }

    inline std::vector<AlgVec<float>> to_aligned(const uint8* data, const size_t idx = 8) {
        const size_t total = idx;
        const size_t vec_size = (total + 7) / 8; // Number of AlgVec<float> needed
        std::vector<AlgVec<float>> vecs(vec_size);

        for (size_t i = 0; i < vec_size; ++i) {
            AlgVec<float>& vec = vecs[i];
            const size_t base_idx = i * 8;
            for (size_t j = 0; j < 8; ++j) {
                if (const size_t data_idx = base_idx + j; data_idx < total) {
                    vec.ptr()[j] = static_cast<float>(data[data_idx]) / 255.0f;
                } else {
                    vec.ptr()[j] = 0.0f; // Padding with zeros
                }
            }
        }
        return vecs;
    }

/*
    inline AlgVec<float> to_aligned(const uint8* data, const size_t idx = 8) {
        const size_t total = idx;
        AlgVec<float> vec;
        for (int i = 0; i < total; i += 8) {
            const size_t block_size = std::min(static_cast<size_t>(8), total - i);

            for (int j = 0; j < block_size; j += 8) {
                vec.ptr()[j] = static_cast<float>(data[i + j]) / 255.0f;
            }
            for (size_t j = block_size; j < 8; ++j) {
                vec.ptr()[j] = 0.0f;
            }
        }
        return vec;
    }
*/
/*
    inline std::vector<uint8> to_uint8(const AlgVec<float>& aligned_vec, const size_t idx = 8) {
        std::vector<uint8> result(idx);
        for (size_t i = 0; i < idx; ++i) {
            float val = aligned_vec.ptr()[i] * 255.0f;
            val = std::clamp(val, 0.0f, 255.0f);
            result[i] = static_cast<uint8>(val);
        }
        return result;
    }
*/

    inline std::vector<uint8> to_uint8(const std::vector<AlgVec<float>>& vec, const size_t total_pixels) {
        std::vector<uint8> data(total_pixels);

        for (size_t block_idx = 0; block_idx < vec.size(); ++block_idx) {
            const AlgVec<float>& block = vec[block_idx];
            for (size_t j = 0; j < 8; ++j) {
                const size_t idx = block_idx * 8 + j;
                if (idx >= total_pixels) break;

                const float val = std::clamp(block.ptr()[j] * 255.0f, 0.0f, 255.0f);
                data[idx] = static_cast<uint8>(val);
            }
        }

        return data;
    }

    inline void save_image(const char* filepath, const uint8* data, const int width, const int height, const int channels) {
        stbi_write_png(filepath, width, height, channels, data, width * channels);
    }
}

#endif //ZIPPYBLOB_IMAGE_HPP