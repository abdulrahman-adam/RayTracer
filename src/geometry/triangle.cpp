#include "geometry/triangle.hpp"

#include <cmath>
#include <utility>

// Below this, the ray is treated as parallel to the triangle, as for Plane.
static constexpr double parallelTolerance = 1e-12;

Triangle::Triangle(const Vector& a, const Vector& b, const Vector& c,
                   std::shared_ptr<const Material> material)
    : _a(a), _b(b), _c(c), _normal((b - a).cross(c - a).normalised()),
      _material(std::move(material))
{
}

const Vector& Triangle::a() const
{
    return _a;
}

const Vector& Triangle::b() const
{
    return _b;
}

const Vector& Triangle::c() const
{
    return _c;
}

const Vector& Triangle::normal() const
{
    return _normal;
}

const Material& Triangle::material() const
{
    return *_material;
}

std::optional<HitInfo> Triangle::hit(const Ray& ray) const
{
    // The Moller-Trumbore algorithm (1997). A point inside the triangle is
    // A + u * e1 + v * e2, with u >= 0, v >= 0 and u + v <= 1. Setting the ray
    // O + t * D equal to it and solving for t, u and v with Cramer's rule
    // gives the steps below.
    const Vector e1 = _b - _a;
    const Vector e2 = _c - _a;

    const Vector p = ray.direction().cross(e2);
    const double det = e1.dot(p);
    if (std::abs(det) < parallelTolerance) {
        return std::nullopt; // The ray runs parallel to the triangle.
    }

    const Vector s = ray.origin() - _a;
    const double u = s.dot(p) / det;
    if (u < 0.0 || u > 1.0) {
        return std::nullopt; // Past the edge from A to C, or beyond B.
    }

    const Vector q = s.cross(e1);
    const double v = ray.direction().dot(q) / det;
    if (v < 0.0 || u + v > 1.0) {
        return std::nullopt; // Past the edge from A to B, or the edge from B to C.
    }

    const double t = e2.dot(q) / det;
    if (t < 0.0) {
        return std::nullopt; // The triangle is behind the ray.
    }

    return HitInfo{ray.at(t), _normal, _material.get(), t};
}
