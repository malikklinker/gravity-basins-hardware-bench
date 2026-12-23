#pragma once

#include <cmath>
#include <cstddef>
#include <vector>

struct Vec2 {
    float x;
    float y;

    Vec2 operator+(const Vec2& other) const {
        return {x + other.x, y + other.y};
    }

    Vec2 operator-(const Vec2& other) const {
        return {x - other.x, y - other.y};
    }

    Vec2 operator*(const float other) const { return {other * x, other * y}; }

    Vec2& operator+=(const Vec2& other) {
        x += other.x;
        y += other.y;
        return *this;
    }
};

inline Vec2 operator*(float s, const Vec2& v) { return {s * v.x, s * v.y}; }

struct Parameters {
    float gravitational_constant;
    float epsilon;
    float gamma;
    float dt;
    float capture_radius_sq;
    float capture_speed_sq;
    int max_steps;
};

inline float dot(const Vec2& a, const Vec2& b) { return a.x * b.x + a.y * b.y; }

struct Attractor {
    Vec2 position;
    float mass;
    std::vector<int> color;
};

struct Vec4 {
    float x;
    float y;
    float z;
    float w;

    Vec2 xy() const { return {x, y}; }
    Vec2 zw() const { return {z, w}; }

    Vec4 operator+(const Vec4& other) const {
        return {x + other.x, y + other.y, z + other.z, w + other.w};
    }

    Vec4 operator-(const Vec4& other) const {
        return {x - other.x, y - other.y, z - other.z, w - other.w};
    }

    Vec4 operator*(float s) const { return {s * x, s * y, s * z, s * w}; }

    Vec4& operator+=(const Vec4& other) {
        x += other.x;
        y += other.y;
        z += other.z;
        w += other.w;
        return *this;
    }
};

inline Vec4 operator*(float s, const Vec4& v) {
    return {s * v.x, s * v.y, s * v.z, s * v.w};
}

inline Vec4 make_vec4(const Vec2& a, const Vec2& b) {
    return {a.x, a.y, b.x, b.y};
}

inline float dot(const Vec4& a, const Vec4& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
}

inline float distance_sq(const Attractor& body, const Vec2& position) {
    return dot(body.position - position, body.position - position);
}

struct Scene {
    const Attractor* bodies;
    std::size_t num_bodies;
    Parameters params;
};

float distance_reciprocal_cubed(const Vec2& position, const Attractor& body,
                                float epsilon);

float gravitational_strength(const Parameters& params, const Attractor& body);

Vec2 acceleration_gravity(const Vec2& position, const Scene& scene);

Vec2 acceleration(const Vec2& position, const Vec2& velocity,
                  const Scene& scene);

Vec4 derivative(const Vec4& state, const Scene& scene);

Vec4 rk4_update(const Vec4& state, const Scene& scene);

bool is_captured(const Vec4& state, const Scene& scene);

const Attractor* captured_by(const Vec4& state, const Scene& scene);

const Attractor* integrate(const Vec4& state, const Scene& scene);

std::vector<int> pixel_color(const Vec4& state, const Scene& scene) {
    const Attractor* attractor = integrate(state, scene);
    if (attractor == nullptr) {
        return {30,30,35};
    } else {
        return attractor->color;
    }
}
