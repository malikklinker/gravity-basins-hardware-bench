#include "CPU_serial/solver.hpp"
#include <cstdint>
#include <fstream>
#include <ios>
#include <vector>

int main() {
  // these are to be read in with input just not right now
  int width = 1920;
  int height = 1080;
  
  std::vector<uint8_t> image(width * height * 3);

  std::ofstream out("output.ppm", std::ios::binary);
}
