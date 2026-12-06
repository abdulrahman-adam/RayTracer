#pragma once

#include <string>

#include "io/image_saver.hpp"

// Saves an image to disk as a JPEG file, using stb_image_write (ADR 0010).
class JpegSaver : public ImageSaver {
public:
    // Encodes `image` as an 8-bit RGB JPEG at quality 90 and writes it to
    // `path`. Colour components are clamped to [0, 1] and scaled to 0-255.
    // JPEG is lossy, so the file holds colours close to the image's, not
    // equal to them. Throws std::runtime_error if writing fails.
    void save(Image& image, const std::string& path) override;
};
