#pragma once

#include <cmath>
#include <type_traits>

namespace geometry {

/// Three-dimensional Cartesian vector with double-precision components.
/// Use vec3d{} for the zero vector; default-initialization leaves the components uninitialized.
struct vec3d {
    double x, y, z;

    /// Add v component-wise in place.
    vec3d& operator+=(const vec3d& v) noexcept {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }

    /// Subtract v component-wise in place.
    vec3d& operator-=(const vec3d& v) noexcept {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }

    /// Multiply each component by s in place.
    vec3d& operator*=(double s) noexcept {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }

    /// Divide each component by s in place. The caller must ensure s is nonzero.
    vec3d& operator/=(double s) noexcept {
        x /= s;
        y /= s;
        z /= s;
        return *this;
    }

    /// Compare corresponding components using exact floating-point equality (no tolerance).
    friend constexpr bool operator==(const vec3d& u, const vec3d& v) noexcept = default;
};

static_assert(std::is_standard_layout<vec3d>::value && std::is_trivial<vec3d>::value);

/// Return v with each component negated.
constexpr vec3d operator-(const vec3d& v) noexcept {
    return vec3d{ -v.x, -v.y, -v.z };
}

/// Return the component-wise sum of u and v.
constexpr vec3d operator+(const vec3d& u, const vec3d& v) noexcept {
    return vec3d{ u.x + v.x, u.y + v.y, u.z + v.z };
}

/// Return the component-wise difference u - v.
constexpr vec3d operator-(const vec3d& u, const vec3d& v) noexcept {
    return vec3d{ u.x - v.x, u.y - v.y, u.z - v.z };
}

/// Return v scaled by s.
constexpr vec3d operator*(const vec3d& v, double s) noexcept {
    return vec3d{ v.x * s, v.y * s, v.z * s };
}

/// Return v scaled by s, with the scalar written first.
constexpr vec3d operator*(double s, const vec3d& v) noexcept {
    return v * s;
}

/// Return v divided component-wise by s. The caller must ensure s is nonzero.
constexpr vec3d operator/(const vec3d& v, double s) noexcept {
    return vec3d{ v.x / s, v.y / s, v.z / s };
}

/// Return the dot product, the sum of the products of corresponding components.
constexpr double dot(const vec3d& u, const vec3d& v) noexcept {
    return u.x * v.x + u.y * v.y + u.z * v.z;
}

/// Return the cross product u x v, oriented by the right-hand rule.
constexpr vec3d cross(const vec3d& u, const vec3d& v) noexcept {
    return { u.y * v.z - u.z * v.y, u.z * v.x - u.x * v.z, u.x * v.y - u.y * v.x };
}

/// Return the squared Euclidean length of v without taking a square root.
constexpr double size_square(const vec3d& v) noexcept {
    return dot(v, v);
}

/// Return the Euclidean length of v.
inline double size(const vec3d& v) noexcept {
    return std::sqrt(size_square(v));
}

/// Normalize v by dividing by its Euclidean length.
/// The caller must ensure the computed length is finite and nonzero.
inline vec3d unity(const vec3d& v) noexcept {
    return v / size(v);
}
} // namespace geometry
