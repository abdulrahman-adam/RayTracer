#include <iostream>
#include <memory>

#include "camera/camera.hpp"
#include "colour/colour.hpp"
#include "geometry/plane.hpp"
#include "geometry/sphere.hpp"
#include "geometry/triangle.hpp"
#include "image/image.hpp"
#include "io/jpeg_saver.hpp"
#include "light/light.hpp"
#include "material/lambert_shader.hpp"
#include "math/vector.hpp"
#include "scene/scene.hpp"

int main()
{
    const int imageWidth = 512;
    const int imageHeight = 512;

    // Describe the scene, lit by a white light high above and a little to the
    // left, close to the camera, so the whole front of the ball and the
    // floor around it are well lit
    Scene scene(Light(Vector(-3, 4, -6), Colour(1.0, 1.0, 1.0)));

    // A yellow ball of radius 5...
    scene.add(std::make_unique<Sphere>(Vector(0, 0, 9), 5,
                                       std::make_shared<LambertShader>(Colour(1.0, 1.0, 0.0))));

    // ...resting on a light grey floor: the plane y = -5, facing up
    scene.add(std::make_unique<Plane>(Vector(0, -5, 0), Vector(0, 1, 0),
                                      std::make_shared<LambertShader>(Colour(1.0, 1.0, 1.0))));

    // A red triangle standing on the floor to the left of the ball. The
    // corners go A, C, B so its normal, (C - A) x (B - A), faces the camera
    // (-z): facing away, Lambert shading would draw it black
    scene.add(std::make_unique<Triangle>(Vector(-7, -5, 6), Vector(-5.5, -1, 6), Vector(-4, -5, 6),
                                         std::make_shared<LambertShader>(Colour(1.0, 0.0, 0.0))));

    // Position and configure the camera
    Camera camera(Vector(0, 0, -1), 2.0);

    Image image(imageWidth, imageHeight);

    // Render the scene into the image
    camera.render(scene, image);

    // Save as JPEG: the screening room's preview tool only opens JPEG files
    JpegSaver saver;
    saver.save(image, "image.jpg");
    std::cout << "Saved image.jpg (" << imageWidth << "x" << imageHeight << ")\n";

    return 0;
}
