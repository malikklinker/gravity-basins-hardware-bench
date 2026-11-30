#include "solver.h"
#include <cmath>

float distance_reciprocal_cubed(const Vec2 &position, const Attractor &body, float epsilon) {
  Vec2 diff = position - body.position;
  float d2 = dot(diff, diff) + epsilon * epsilon;
  float d  = std::sqrt(d2);
  float inv_d3 = 1.0f / (d2 * d);
  return inv_d3;
}
float gravitational_strength(const Parameters parameters,
                             const Attractor &body) {
  return parameters.gravitational_constant * body.mass;
}
Vec2 acceleration_gravity(const Vec2 &position, std::vector<Attractor> &bodies,
                          Parameters parameters) {
  Vec2 acceleration = {0, 0};
  for (std::size_t i = 0; i < bodies.size(); i++) {
    Attractor body = bodies[i];
    Vec2 acceleration_i =
        gravitational_strength(parameters, body) *
        distance_reciprocal_cubed(position, body, parameters.epsilon) *
        (position - body.position);
    acceleration = acceleration + acceleration_i;
  }
  return acceleration * -1.0f;
}
Vec2 acceleration(const Vec2 &position, Vec2 &velocity,
                  std::vector<Attractor> &bodies, Parameters parameters) {
  return parameters.gamma * velocity +
         acceleration_gravity(position, bodies, parameters);
}
