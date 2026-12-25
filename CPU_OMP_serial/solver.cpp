#include "solver.hpp"
#include <cmath>
#include <cstddef>

float distance_reciprocal_cubed(const Vec2& position, const Attractor& body,
                                float epsilon) {
    Vec2 diff = position - body.position;
    float d2 = dot(diff, diff) + epsilon * epsilon;
    float d = std::sqrt(d2);
    float inv_d3 = 1.0f / (d2 * d);
    return inv_d3;
}
float gravitational_strength(const Parameters& params, const Attractor& body) {
    return params.gravitational_constant * body.mass;
}

Vec2 acceleration_gravity(const Vec2& position, const Scene& scene) {
    Vec2 acceleration = {0, 0};
    for (std::size_t i = 0; i < scene.num_bodies; i++) {
        const Attractor& body = scene.bodies[i];
        Vec2 acceleration_i =
            gravitational_strength(scene.params, body) *
            distance_reciprocal_cubed(position, body, scene.params.epsilon) *
            (position - body.position);
        acceleration += acceleration_i;
    }
    return acceleration * -1.0f;
}

Vec2 acceleration(const Vec2& position, const Vec2& velocity,
                  const Scene& scene) {
    return -scene.params.gamma * velocity +
           acceleration_gravity(position, scene);
}

Vec4 derivative(const Vec4& state, const Scene& scene) {
    Vec2 accel = acceleration(state.xy(), state.zw(), scene);
    return make_vec4(state.zw(), accel);
}

Vec4 rk4_update(const Vec4& state, const Scene& scene) {
    float dt = scene.params.dt;
    Vec4 k_1 = derivative(state, scene);
    Vec4 k_2 = derivative(state + 0.5f * dt * k_1, scene);
    Vec4 k_3 = derivative(state + 0.5f * dt * k_2, scene);
    Vec4 k_4 = derivative(state + dt * k_3, scene);
    Vec4 new_state =
        state + (dt / 6.0f) * (k_1 + 2.0f * k_2 + 2.0f * k_3 + k_4);
    return new_state;
}

// pointers used for optionals, so I can return nullptr if we dont find one, I
// could use std::optional but because we are porting this to cuda it doesnt
// make sense.
const Attractor* captured_by(const Vec4& state, const Scene& scene) {
    if (dot(state.zw(), state.zw()) >= scene.params.capture_speed_sq) {
        return nullptr;
    }
    Vec2 position = state.xy();
    for (std::size_t i = 0; i < scene.num_bodies; ++i) {
        const Attractor& attractor = scene.bodies[i];
        if (distance_sq(attractor, position) < scene.params.capture_radius_sq) {
            return &attractor;
        }
    }
    return nullptr;
}

const Attractor* integrate(const Vec4& state, const Scene& scene) {
    Vec4 current = state;
    for (std::size_t i = 0; i < scene.params.max_steps; ++i) {
        if (const Attractor* hit = captured_by(current, scene)) {
            return hit;
        }
        current = rk4_update(current, scene);
    }
    return nullptr;
}
Color pixel_color(const Vec4& state, const Scene& scene) {
    const float dot_radius = 0.04f;
    const Vec2 position = state.xy();
    for (std::size_t i = 0; i < scene.num_bodies; ++i) {
        if (distance_sq(scene.bodies[i], position) < dot_radius * dot_radius) {
            return {45, 45, 45};
        }
    }

    const Attractor* attractor = integrate(state, scene);
    if (attractor == nullptr) {
        return {30, 30, 35};
    }
    return attractor->color;
}

void render_image(uint8_t* image, const Viewport& view, const Scene& scene) {
    const std::size_t total_pixels = view.width * view.height;
    #pragma omp parallel for schedule(dynamic, 1024)
    for (std::size_t i = 0; i < total_pixels; ++i) {
        std::size_t x = i % view.width;
        std::size_t y = i / view.width;
        float wx = view.x_min +
                   (static_cast<float>(x) / (view.width - 1)) *
                       (view.x_max - view.x_min);
        float wy = view.y_max -
                   (static_cast<float>(y) / (view.height - 1)) *
                       (view.y_max - view.y_min);
        Vec4 state = {wx, wy, 0.0f, 0.0f};
        Color c = pixel_color(state, scene);
        std::size_t idx = i * 3;
        image[idx + 0] = c.r;
        image[idx + 1] = c.g;
        image[idx + 2] = c.b;
    }
}
