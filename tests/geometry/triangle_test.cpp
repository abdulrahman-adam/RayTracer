#include <gtest/gtest.h>

#include <memory>
#include <optional>

#include "colour/colour.hpp"
#include "geometry/hit_info.hpp"
#include "geometry/shape.hpp"
#include "geometry/triangle.hpp"
#include "material/flat_shader.hpp"
#include "ray/ray.hpp"
#include "test_helpers.hpp"

static const auto grey = std::make_shared<FlatShader>(Colour(0.5, 0.5, 0.5));

// Most tests use the same triangle: the right-angled corner at A(0, 0, 5),
// with B one unit along x and C one unit along y, in the plane z = 5.
static Triangle unitTriangle()
{
    return Triangle(Vector(0.0, 0.0, 5.0), Vector(1.0, 0.0, 5.0), Vector(0.0, 1.0, 5.0), grey);
}

TEST(Triangle, StoresCornersAndMaterial)
{
    const Triangle triangle = unitTriangle();

    expectVector(triangle.a(), 0.0, 0.0, 5.0);
    expectVector(triangle.b(), 1.0, 0.0, 5.0);
    expectVector(triangle.c(), 0.0, 1.0, 5.0);
    EXPECT_EQ(&triangle.material(), grey.get());
}

// The normal is (B - A) x (C - A) = (1, 0, 0) x (0, 1, 0) = (0, 0, 1),
// already of length 1.
TEST(Triangle, NormalIsTheCrossProductOfTheEdges)
{
    const Triangle triangle = unitTriangle();

    expectVector(triangle.normal(), 0.0, 0.0, 1.0);
}

// The edges (0, 0, 0) -> (2, 0, 0) and (0, 0, 0) -> (0, 3, 0) give the cross
// product (0, 0, 6), which is stored with length 1.
TEST(Triangle, NormalIsNormalised)
{
    const Triangle triangle(Vector(0.0, 0.0, 0.0), Vector(2.0, 0.0, 0.0), Vector(0.0, 3.0, 0.0),
                            grey);

    expectVector(triangle.normal(), 0.0, 0.0, 1.0);
}

// Swapping two corners turns the triangle to face the other way.
TEST(Triangle, CornerOrderDecidesWhichWayTheNormalFaces)
{
    const Triangle triangle(Vector(0.0, 0.0, 5.0), Vector(0.0, 1.0, 5.0), Vector(1.0, 0.0, 5.0),
                            grey);

    expectVector(triangle.normal(), 0.0, 0.0, -1.0);
}

// Straight along z from (0.25, 0.25, 0), the ray reaches the plane z = 5
// at t = 5, inside the triangle.
TEST(Triangle, RayThroughTheInsideHitsIt)
{
    const Triangle triangle = unitTriangle();
    Ray ray(Vector(0.25, 0.25, 0.0), Vector(0.0, 0.0, 1.0));

    const std::optional<HitInfo> hit = triangle.hit(ray);

    ASSERT_TRUE(hit.has_value());
    EXPECT_DOUBLE_EQ(hit->t, 5.0);
    expectVector(hit->point, 0.25, 0.25, 5.0);
    expectVector(hit->normal, 0.0, 0.0, 1.0);
}

// From the origin along (1, 1, 10), the ray reaches z = 5 at t = 0.5,
// at (0.5, 0.5, 5): on the long edge from B to C, which counts as inside.
TEST(Triangle, RayAtAnAngleHitsItOnTheEdge)
{
    const Triangle triangle = unitTriangle();
    Ray ray(Vector(0.0, 0.0, 0.0), Vector(1.0, 1.0, 10.0));

    const std::optional<HitInfo> hit = triangle.hit(ray);

    ASSERT_TRUE(hit.has_value());
    EXPECT_DOUBLE_EQ(hit->t, 0.5);
    expectVector(hit->point, 0.5, 0.5, 5.0);
}

TEST(Triangle, HitCarriesTheTriangleMaterial)
{
    const Triangle triangle = unitTriangle();
    Ray ray(Vector(0.25, 0.25, 0.0), Vector(0.0, 0.0, 1.0));

    const std::optional<HitInfo> hit = triangle.hit(ray);

    ASSERT_TRUE(hit.has_value());
    EXPECT_EQ(hit->material, grey.get());
}

// The ray reaches the plane z = 5 at (2, 2, 5), outside the triangle.
TEST(Triangle, IsMissedByRayOutsideIt)
{
    const Triangle triangle = unitTriangle();
    Ray ray(Vector(2.0, 2.0, 0.0), Vector(0.0, 0.0, 1.0));

    EXPECT_FALSE(triangle.hit(ray).has_value());
}

// (-0.5, 0.25, 5) is on the far side of the edge from A to C.
TEST(Triangle, IsMissedByRayPastTheEdgeFromAToC)
{
    const Triangle triangle = unitTriangle();
    Ray ray(Vector(-0.5, 0.25, 0.0), Vector(0.0, 0.0, 1.0));

    EXPECT_FALSE(triangle.hit(ray).has_value());
}

// (0.6, 0.6, 5) is inside the square on A, B and C but past the long edge
// from B to C, where x + y = 1.
TEST(Triangle, IsMissedByRayPastTheLongEdge)
{
    const Triangle triangle = unitTriangle();
    Ray ray(Vector(0.6, 0.6, 0.0), Vector(0.0, 0.0, 1.0));

    EXPECT_FALSE(triangle.hit(ray).has_value());
}

// Starting at z = 10 and going further along z, the ray would need t = -5.
TEST(Triangle, IsMissedWhenItIsBehindTheRay)
{
    const Triangle triangle = unitTriangle();
    Ray ray(Vector(0.25, 0.25, 10.0), Vector(0.0, 0.0, 1.0));

    EXPECT_FALSE(triangle.hit(ray).has_value());
}

// Along x the ray stays at z = 0, parallel to the triangle in z = 5.
TEST(Triangle, IsMissedByRayParallelToIt)
{
    const Triangle triangle = unitTriangle();
    Ray ray(Vector(0.25, 0.25, 0.0), Vector(1.0, 0.0, 0.0));

    EXPECT_FALSE(triangle.hit(ray).has_value());
}

// A triangle can be used wherever a Shape is expected (Liskov substitution).
TEST(Triangle, IsHitThroughTheShapeInterface)
{
    const Triangle triangle = unitTriangle();
    const Shape& shape = triangle;
    Ray ray(Vector(0.25, 0.25, 0.0), Vector(0.0, 0.0, 1.0));

    const std::optional<HitInfo> hit = shape.hit(ray);

    ASSERT_TRUE(hit.has_value());
    expectVector(hit->point, 0.25, 0.25, 5.0);
    EXPECT_EQ(hit->material, grey.get());
}
