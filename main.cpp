#if !defined(CPU_SERIAL) && !defined(CPU_OMP_SERIAL)
    #define CPU_OMP_SERIAL
#endif

#ifdef CPU_SERIAL
    #include "CPU_serial/solver.hpp"
#endif

#ifdef CPU_OMP_SERIAL
    #include "CPU_OMP_serial/solver.hpp"
#endif

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <ios>
#include <iostream>
#include <vector>

int main() {
    // these are to be read in with input just not right now
    const std::size_t width = 1920;
    const std::size_t height = 1080;

    const float aspect = static_cast<float>(width) / static_cast<float>(height);
    const float y_min = -2.0f;
    const float y_max = 2.0f;
    const float x_min = y_min * aspect;
    const float x_max = y_max * aspect;

    const Parameters params = {
        1.0f,        // gravitational_constant
        0.25f,       // epsilon
        0.2f,        // gamma
        0.02f,       // dt
        0.1f * 0.1f, // capture_radius_sq
        0.1f * 0.1f, // capture_speed_sq
        5000,        // max_steps
    };

    const std::vector<Attractor> bodies = {
        {{0.0f, 1.0f}, 1.0f, {235, 87, 87}},          // red
        {{-0.8660254f, -0.5f}, 1.0f, {47, 128, 237}}, // blue
        {{0.8660254f, -0.5f}, 1.0f, {39, 174, 96}},   // green
    };

    const Viewport view = {width, height, x_min, x_max, y_min, y_max};
    const Scene scene = {bodies.data(), bodies.size(), params};

    std::vector<uint8_t> image(width * height * 3);

    auto start = std::chrono::steady_clock::now();
    render_image(image.data(), view, scene);
    auto end = std::chrono::steady_clock::now();

    double ms =
        std::chrono::duration<double, std::milli>(end - start).count();
    std::cout << "Render time: " << ms << " ms\n";

    std::ofstream out("output.ppm", std::ios::binary);
    out << "P6\n" << width << " " << height << "\n255\n";
    out.write(reinterpret_cast<const char*>(image.data()), image.size());
    return 0;
}
