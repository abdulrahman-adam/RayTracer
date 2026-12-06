#pragma once

#include <memory>
#include <optional>

#include "geometry/hit_info.hpp"
#include "geometry/shape.hpp"
#include "material/material.hpp"
#include "math/vector.hpp"
#include "ray/ray.hpp"

// A flat triangle in 3D space, given by its three corners and the material
// that decides its colour. Meshes are made of them.
class Triangle : public Shape {
public:
    // Creates the triangle with corners `a`, `b` and `c`, and `material`.
    // The order of the corners decides which way it faces: its normal is
    // (b - a) x (c - a), stored with length 1. The corners must not all lie
    // on one line. The material is shared, so several shapes can use it.
    Triangle(const Vector& a, const Vector& b, const Vector& c,
             std::shared_ptr<const Material> material);

    // Read-only access to the corners, the normal (length 1) and the material.
    const Vector& a() const;
    const Vector& b() const;
    const Vector& c() const;
    const Vector& normal() const;
    const Material& material() const;

    // Where `ray` hits the triangle (edges included), with the triangle's
    // normal and material. Returns std::nullopt when the ray misses it, runs
    // parallel to it, or when the triangle is behind it.
    std::optional<HitInfo> hit(const Ray& ray) const override;

private:
    Vector _a;
    Vector _b;
    Vector _c;
    Vector _normal;
    std::shared_ptr<const Material> _material;
};
