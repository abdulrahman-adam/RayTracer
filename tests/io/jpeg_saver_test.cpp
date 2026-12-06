#include <gtest/gtest.h>

#include <cstddef>
#include <filesystem>
#include <stdexcept>
#include <string>

// The decoder's code is compiled here, once, for the tests only.
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include "colour/colour.hpp"
#include "image/image.hpp"
#include "io/image_saver.hpp"
#include "io/jpeg_saver.hpp"

// A JPEG path in the system temp directory, removed when the test ends.
class TempJpeg {
public:
    explicit TempJpeg(const std::string& name)
        : _path(std::filesystem::temp_directory_path() / name)
    {
    }
    ~TempJpeg() { std::filesystem::remove(_path); }

    std::string path() const { return _path.string(); }

private:
    std::filesystem::path _path;
};

// An image of `width` by `height` pixels, all of one colour. JPEG keeps a
// flat colour best, so its pixels decode back close to the colour saved.
static Image filledImage(unsigned int width, unsigned int height, const Colour& colour)
{
    Image image(width, height);
    for (unsigned int y = 0; y < height; ++y) {
        for (unsigned int x = 0; x < width; ++x) {
            image.setPixel(x, y, colour);
        }
    }
    return image;
}

// The pixels of a decoded JPEG, freed when the test ends.
class DecodedJpeg {
public:
    explicit DecodedJpeg(const std::string& path)
        : _pixels(stbi_load(path.c_str(), &_width, &_height, &_channels, 3))
    {
    }
    ~DecodedJpeg() { stbi_image_free(_pixels); }
    DecodedJpeg(const DecodedJpeg&) = delete;
    DecodedJpeg& operator=(const DecodedJpeg&) = delete;

    bool loaded() const { return _pixels != nullptr; }
    int width() const { return _width; }
    int height() const { return _height; }

    // The red, green or blue byte (`channel` 0, 1 or 2) of pixel `index`.
    int byte(std::size_t index, std::size_t channel) const { return _pixels[index * 3 + channel]; }

private:
    int _width = 0;
    int _height = 0;
    int _channels = 0;
    unsigned char* _pixels;
};

// JPEG is lossy (ADR 0010): a decoded byte may differ a little from the one
// saved, so bytes are compared within this tolerance.
static constexpr int tolerance = 5;

// Checks every pixel of `jpeg` is within the tolerance of (r, g, b).
static void expectEveryPixelNear(const DecodedJpeg& jpeg, int r, int g, int b)
{
    const std::size_t count = static_cast<std::size_t>(jpeg.width() * jpeg.height());
    for (std::size_t i = 0; i < count; ++i) {
        EXPECT_NEAR(jpeg.byte(i, 0), r, tolerance) << "red of pixel " << i;
        EXPECT_NEAR(jpeg.byte(i, 1), g, tolerance) << "green of pixel " << i;
        EXPECT_NEAR(jpeg.byte(i, 2), b, tolerance) << "blue of pixel " << i;
    }
}

// (1, 0.5, 0) is saved as the bytes (255, 128, 0): 0.5 * 255 = 127.5,
// rounded to 128.
TEST(JpegSaver, WritesAFileThatReadsBackAsTheImage)
{
    Image image = filledImage(8, 4, Colour(1.0, 0.5, 0.0));
    TempJpeg file("raytracer_jpeg_saver_test.jpg");

    JpegSaver saver;
    saver.save(image, file.path());

    DecodedJpeg jpeg(file.path());
    ASSERT_TRUE(jpeg.loaded()) << stbi_failure_reason();
    EXPECT_EQ(jpeg.width(), 8);
    EXPECT_EQ(jpeg.height(), 4);
    expectEveryPixelNear(jpeg, 255, 128, 0);
}

// -0.5 is clamped to 0 and 5.0 to 1, so the bytes are (0, 64, 255):
// 0.25 * 255 = 63.75, rounded to 64.
TEST(JpegSaver, ClampsComponentsOutsideZeroToOne)
{
    Image image = filledImage(8, 8, Colour(-0.5, 0.25, 5.0));
    TempJpeg file("raytracer_jpeg_saver_clamp_test.jpg");

    JpegSaver saver;
    saver.save(image, file.path());

    DecodedJpeg jpeg(file.path());
    ASSERT_TRUE(jpeg.loaded()) << stbi_failure_reason();
    expectEveryPixelNear(jpeg, 0, 64, 255);
}

TEST(JpegSaver, ThrowsWhenTheFileCannotBeWritten)
{
    Image image(1, 1);
    const std::string path =
        (std::filesystem::temp_directory_path() / "no_such_dir_raytracer" / "out.jpg").string();

    JpegSaver saver;
    EXPECT_THROW(saver.save(image, path), std::runtime_error);
}

// A JpegSaver can be used wherever an ImageSaver is expected (Liskov
// substitution), which is how main chooses the output format.
TEST(JpegSaver, SavesThroughTheImageSaverInterface)
{
    Image image = filledImage(8, 8, Colour(1.0, 1.0, 1.0));
    TempJpeg file("raytracer_jpeg_saver_interface_test.jpg");

    JpegSaver jpegSaver;
    ImageSaver& saver = jpegSaver;
    saver.save(image, file.path());

    DecodedJpeg jpeg(file.path());
    ASSERT_TRUE(jpeg.loaded()) << stbi_failure_reason();
    expectEveryPixelNear(jpeg, 255, 255, 255);
}
