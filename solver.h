#pragma once

#include <cmath>
#include <cstddef>
#include <vector>

struct Vec2 {
  float x;
  float y;

  Vec2 operator+(const Vec2 &other) const {
    return {x + other.x, y + other.y};
  }

  Vec2 operator-(const Vec2 &other) const {
    return {x - other.x, y - other.y};
  }

  Vec2 operator*(const float other) const {
    return {other * x, other * y};
  }

  Vec2 &operator+=(const Vec2 &other) {
    x += other.x;
    y += other.y;
    return *this;
  }
};

inline Vec2 operator*(float s, const Vec2 &v) {
  return {s * v.x, s * v.y};
}

struct Parameters {
  float gravitational_constant;
  float epsilon;
  float gamma;
};

inline float dot(const Vec2 &a, const Vec2 &b) {
  return a.x * b.x + a.y * b.y;
}

struct Attractor {
  Vec2 position;
  Vec2 momentum;
  float mass;
};

float distance_reciprocal_cubed(const Vec2 &position, const Attractor &body, const float epsilon);

float gravitational_strength(const Parameters parameters,
                             const Attractor &body);

Vec2 acceleration_gravity(const Vec2 &position, std::vector<Attractor> &bodies,
                          Parameters parameters);

Vec2 acceleration(const Vec2 &position, Vec2 &velocity,
                  std::vector<Attractor> &bodies, Parameters parameters);

std::vector<int> pixel_color(const Vec2 &position) {

}
