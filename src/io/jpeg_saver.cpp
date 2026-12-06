#include "io/jpeg_saver.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <vector>

// The encoder's code is compiled here, once, for the whole program.
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb_image_write.h>

// From 1 (smallest file, worst image) to 100 (largest file, best image).
static constexpr int quality = 90;

// Converts a colour component in [0, 1] to a byte in [0, 255].
static unsigned char toByte(double component)
{
    const double clamped = std::clamp(component, 0.0, 1.0);
    return static_cast<unsigned char>(std::lround(clamped * 255.0));
}

void JpegSaver::save(Image& image, const std::string& path)
{
    const unsigned int width = image.width();
    const unsigned int height = image.height();

    // stb_image_write expects RGB bytes, row by row from the top-left.
    // JPEG has no alpha channel.
    std::vector<unsigned char> rgb;
    rgb.reserve(static_cast<std::size_t>(width) * height * 3);
    for (unsigned int y = 0; y < height; ++y) {
        for (unsigned int x = 0; x < width; ++x) {
            const Colour& colour = image.pixel(x, y);
            rgb.push_back(toByte(colour.r()));
            rgb.push_back(toByte(colour.g()));
            rgb.push_back(toByte(colour.b()));
        }
    }

    const int written = stbi_write_jpg(path.c_str(), static_cast<int>(width),
                                       static_cast<int>(height), 3, rgb.data(), quality);
    if (written == 0) {
        throw std::runtime_error("Failed to save JPEG '" + path + "'");
    }
}
