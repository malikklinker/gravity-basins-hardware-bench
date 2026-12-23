#include "solver.hpp"
#include <cmath>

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
    return scene.params.gamma * velocity +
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
    Vec4 new_state = state + dt * 1.0f / 6.0f * (k_1 + k_2 + k_3 + k_4);
    return new_state;
}

// pointers used for optionals, so I can return nullptr if we dont find one, I could use std::optional but because we are porting this to cuda it doesnt make sense.
const Attractor* captured_by(const Vec4& state, const Scene& scene) {
    Vec2 position = {state.x, state.y};
    for (std::size_t i = 0; i < scene.num_bodies; ++i) {
        const Attractor& attractor = scene.bodies[i];
        if (distance_sq(attractor, position) <
            scene.params.epsilon * scene.params.epsilon) {
            return &attractor;
        }
    }
    return nullptr;
}

bool is_captured(const Vec4& state, const Scene& scene) {
    const Vec2 position = {state.x, state.y};
    for (std::size_t i = 0; i < scene.num_bodies; ++i) {
        const Attractor& attractor = scene.bodies[i];
        if (distance_sq(attractor, position) >
            scene.params.epsilon * scene.params.epsilon) {
            return true;
        }
    }
    return false;
}

const Attractor* integrate(const Vec4& state, const Scene& scene) {
    Vec4 new_state = rk4_update(state, scene);
    for (std::size_t i = 0; i < scene.params.max_steps; ++i) {
        if (is_captured(state, scene)) {
            return captured_by(state, scene);
        }
        new_state = rk4_update(new_state, scene);
    }
    return nullptr;
}
