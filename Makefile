CXX      := g++
CXXFLAGS := -std=c++17 -O3 -Wall -Wextra

SERIAL_HDRS := CPU_serial/solver.hpp
OMP_HDRS    := CPU_OMP_serial/solver.hpp
SERIAL_SRCS := main.cpp CPU_serial/solver.cpp
OMP_SRCS    := main.cpp CPU_OMP_serial/solver.cpp

.PHONY: all run run_omp debug clean

all: cpu_serial cpu_omp

cpu_serial: $(SERIAL_SRCS) $(SERIAL_HDRS)
	$(CXX) $(CXXFLAGS) -DCPU_SERIAL -Wno-unknown-pragmas $(SERIAL_SRCS) -o $@

cpu_omp: $(OMP_SRCS) $(OMP_HDRS)
	$(CXX) $(CXXFLAGS) -DCPU_OMP_SERIAL -fopenmp $(OMP_SRCS) -o $@

debug: $(SERIAL_SRCS) $(SERIAL_HDRS)
	$(CXX) -std=c++17 -g -O0 -Wall -Wextra -DCPU_SERIAL -Wno-unknown-pragmas -fsanitize=address,undefined $(SERIAL_SRCS) -o cpu_serial

run: cpu_serial
	./cpu_serial

run_omp: cpu_omp
	./cpu_omp

clean:
	rm -f cpu_serial cpu_omp output.ppm
