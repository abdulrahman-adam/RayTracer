#include <gtest/gtest.h>

#include "math/vector.hpp"

TEST(Vector, DefaultsToZero)
{
    Vector v;

    EXPECT_DOUBLE_EQ(v.x(), 0.0);
    EXPECT_DOUBLE_EQ(v.y(), 0.0);
    EXPECT_DOUBLE_EQ(v.z(), 0.0);
}

TEST(Vector, AddsTwoVectors)
{
    Vector a(1.0, 2.0, 3.0);
    Vector b(4.0, 5.0, 6.0);

    Vector result = a + b;

    EXPECT_DOUBLE_EQ(result.x(), 5.0);
    EXPECT_DOUBLE_EQ(result.y(), 7.0);
    EXPECT_DOUBLE_EQ(result.z(), 9.0);
}

TEST(Vector, SubtractsTwoVectors)
{
    Vector a(-1.0, 4.0, 0.0);
    Vector b(-5.0, 2.0, 1.0);

    Vector result = a - b;

    EXPECT_DOUBLE_EQ(result.x(), 4.0);
    EXPECT_DOUBLE_EQ(result.y(), 2.0);
    EXPECT_DOUBLE_EQ(result.z(), -1.0);
}

TEST(Vector, MultipliesByScalar)
{
    Vector v(1.0, -2.0, 3.5);

    Vector result = v * 2.0;

    EXPECT_DOUBLE_EQ(result.x(), 2.0);
    EXPECT_DOUBLE_EQ(result.y(), -4.0);
    EXPECT_DOUBLE_EQ(result.z(), 7.0);
}

TEST(Vector, MultipliesScalarByVector)
{
    Vector v(1.0, -2.0, 3.5);

    Vector result = 2.0 * v;

    EXPECT_DOUBLE_EQ(result.x(), 2.0);
    EXPECT_DOUBLE_EQ(result.y(), -4.0);
    EXPECT_DOUBLE_EQ(result.z(), 7.0);
}

TEST(Vector, ComputesDotProduct)
{
    Vector a(1.0, 2.0, 3.0);
    Vector b(4.0, 5.0, 6.0);

    EXPECT_DOUBLE_EQ(a.dot(b), 32.0);
}

TEST(Vector, DotProductOfPerpendicularVectorsIsZero)
{
    Vector a(1.0, 0.0, 0.0);
    Vector b(0.0, 1.0, 0.0);

    EXPECT_DOUBLE_EQ(a.dot(b), 0.0);
}

TEST(Vector, CrossProductOfXAndYIsZ)
{
    Vector x(1.0, 0.0, 0.0);
    Vector y(0.0, 1.0, 0.0);

    Vector result = x.cross(y);

    EXPECT_DOUBLE_EQ(result.x(), 0.0);
    EXPECT_DOUBLE_EQ(result.y(), 0.0);
    EXPECT_DOUBLE_EQ(result.z(), 1.0);
}

TEST(Vector, ComputesCrossProduct)
{
    // (3*7 - 4*6, 4*5 - 2*7, 2*6 - 3*5) = (21 - 24, 20 - 14, 12 - 15)
    Vector a(2.0, 3.0, 4.0);
    Vector b(5.0, 6.0, 7.0);

    Vector result = a.cross(b);

    EXPECT_DOUBLE_EQ(result.x(), -3.0);
    EXPECT_DOUBLE_EQ(result.y(), 6.0);
    EXPECT_DOUBLE_EQ(result.z(), -3.0);
}

TEST(Vector, CrossProductOfAVectorWithItselfIsZero)
{
    Vector a(2.0, 3.0, 4.0);

    Vector result = a.cross(a);

    EXPECT_DOUBLE_EQ(result.x(), 0.0);
    EXPECT_DOUBLE_EQ(result.y(), 0.0);
    EXPECT_DOUBLE_EQ(result.z(), 0.0);
}

TEST(Vector, SwappingTheOrderFlipsTheCrossProduct)
{
    Vector a(2.0, 3.0, 4.0);
    Vector b(5.0, 6.0, 7.0);

    Vector ab = a.cross(b);
    Vector ba = b.cross(a);

    EXPECT_DOUBLE_EQ(ba.x(), -ab.x());
    EXPECT_DOUBLE_EQ(ba.y(), -ab.y());
    EXPECT_DOUBLE_EQ(ba.z(), -ab.z());
}

TEST(Vector, NormalisedDividesEachComponentByTheLength)
{
    Vector v(3.0, 4.0, 0.0);

    Vector result = v.normalised();

    EXPECT_DOUBLE_EQ(result.x(), 3.0 / 5.0);
    EXPECT_DOUBLE_EQ(result.y(), 4.0 / 5.0);
    EXPECT_DOUBLE_EQ(result.z(), 0.0);
}
