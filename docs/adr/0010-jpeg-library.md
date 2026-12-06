# 10. Use stb_image_write to encode JPEG images

## Context

The screening room's preview tool only opens JPEG files, so the ray tracer must save its renders as JPEG. Saving goes through the `ImageSaver` interface (ADR 0007), and today its only implementation is `PngSaver`. LodePNG only writes PNG. JPEG encoding needs a colour-space conversion, a discrete cosine transform, quantisation and Huffman coding, which we do not want to write ourselves.

A new format should be new code: a second `ImageSaver` subclass, `JpegSaver`, with no change to `ImageSaver` or `PngSaver`.

Alternatives:

- **stb_image_write.** Public domain or MIT (the user's choice), a single header, no dependencies. It writes PNG, BMP, TGA, HDR and JPEG with one call, `stbi_write_jpg`. We already surveyed it for PNG in ADR 0007. Its sister header in the same repository, `stb_image.h`, decodes JPEG, so the tests can read a saved file back. A C-style API.
- **libjpeg-turbo.** The reference JPEG library, used by browsers and operating systems, and the fastest. But it is a large project with its own CMake build, and its SIMD code needs the NASM assembler, one more tool to install on Windows and in the dev container (or to turn off). Its API is verbose: compressing one image takes a dozen calls on a `jpeg_compress_struct`.
- **TooJpeg.** zlib license, one small `.cpp` and `.h`, no dependencies. But it is not widely used, it only writes JPEG, and it hands the output back one byte at a time through a callback, so we would write the file handling ourselves. The tests would still need another library to decode the file back.

## Decision

We use stb_image_write (public domain / MIT) to encode JPEG files, and `stb_image.h` from the same repository to decode them in the tests.

- The top-level `CMakeLists.txt` downloads the stb repository at configure time with `FetchContent`, as ADR 0007 does for LodePNG. Nothing has to be installed.
- stb has no release tags, so we pin it to a commit (`6b5799bae8a1fe3792691ef4b72ae26434c3e799`, stb_image_write v1.19, stb_image v2.34) and check the archive with a SHA-256 hash.
- stb ships no `CMakeLists.txt` and is header-only. We declare an `INTERFACE` target, `stb`, with its include directory marked `SYSTEM`, so our warning flags are not applied to its headers.
- The implementation is compiled once: `src/io/jpeg_saver.cpp` defines `STB_IMAGE_WRITE_IMPLEMENTATION` before it includes `stb_image_write.h`, and only the JPEG saver test defines `STB_IMAGE_IMPLEMENTATION` before it includes `stb_image.h`.
- `raytracer_core` links `stb` privately; only `src/io/jpeg_saver.cpp` uses it. `raytracer_tests` also links it, to decode saved files and check their pixels.
- `JpegSaver` saves at quality 90, a common balance between file size and visible artefacts.

## Status

Proposed

## Consequences

- JPEG encoding needs no system packages and no extra tools, on Windows or in the dev container.
- `JpegSaver` is a new `ImageSaver` subclass: `ImageSaver`, `PngSaver` and the rest of the engine do not change (open/closed principle). `main` chooses which saver to use.
- JPEG is lossy: the decoded pixels are close to the saved colours, not equal to them. The JPEG tests compare colours with a tolerance instead of exact bytes, and use images of one flat colour, which JPEG keeps best.
- JPEG has no alpha channel. Our images have none either, so `JpegSaver` writes 3 bytes per pixel (RGB).
- The pinned commit and hash mean every machine builds the same stb. The first configure needs network access to download it.
- Updating stb means changing both the commit in the URL and the hash. If GitHub ever regenerates the commit archive with different bytes, the hash check fails and the hash must be updated.
- stb's API is C-style: `stbi_write_jpg` takes a file name and a raw byte buffer and returns 0 on failure, so `JpegSaver` turns that into a `std::runtime_error`, as `PngSaver` does.
