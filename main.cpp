#include <zippyblob.hpp>

using namespace zippy;

int main() {
    int width, height, channels;

    const uint8* img = load_image(R"(C:\software\Cpp\projects\ZippyBlob\dist\images.jpg)", &width, &height, &channels, 4);

    std::vector<AlgVec<float>> vec = to_aligned(img, width * height * channels);

    const vec8f brightness = broadcast(20.0f / 255.0f);

    for (auto & block : vec) {
        vec8f color = load_u(block.ptr());
        adjust_brightness(color, brightness);
        store_u(block.ptr(), color);
    }

    const std::vector<uint8> output = to_uint8(vec, width * height * channels);

    save_image(R"(C:\software\Cpp\projects\ZippyBlob\dist\output.jpg)", output.data(), width, height, channels);

    std::cout << "Image saved successfully" << std::endl;
    return 0;
}