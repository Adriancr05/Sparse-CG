# University of La Laguna
# School of Engineering and Technology
# Bachelor's Degree in Computer Engineering
# Bachelor's Thesis
#
# Efficient Sparse Linear Solvers on GPUs:
# Automatic Configuration Selection for Time and Energy
#
# @author Adrián Castro Rodríguez
# @since Dec 30 2026
#
# @file Makefile
# @brief Builds the sequential and OpenMP versions of the solver.
#
# Usage:
#   make          sequential version  (./sparse-cg)
#   make omp      OpenMP version      (./sparse-cg-omp)
#   make both     both versions
#   make clean    removes build files and executables

TARGET = sparse-cg
TARGET_OMP = $(TARGET)-omp

IDIR = include
SDIR = src
BDIR = build

CXX = g++
CXXFLAGS = -I$(IDIR) -std=c++20 -O3 -march=native -Wall -Wextra -g # -fsanitize=address

# Without OpenMP, #pragma omp lines are ignored: do not warn about them.
SEQ_FLAGS = -Wno-unknown-pragmas
OMP_FLAGS = -fopenmp

SOURCES = $(shell find $(SDIR) -name "*.cc")

OBJ = $(patsubst $(SDIR)/%.cc, $(BDIR)/seq/%.o, $(SOURCES))
OBJ_OMP = $(patsubst $(SDIR)/%.cc, $(BDIR)/omp/%.o, $(SOURCES))

all: $(TARGET)

omp: $(TARGET_OMP)

both: $(TARGET) $(TARGET_OMP)

$(BDIR)/seq/%.o: $(SDIR)/%.cc
	@mkdir -p $(dir $@)
	$(CXX) -c -MMD -MP -o $@ $< $(CXXFLAGS) $(SEQ_FLAGS)

$(BDIR)/omp/%.o: $(SDIR)/%.cc
	@mkdir -p $(dir $@)
	$(CXX) -c -MMD -MP -o $@ $< $(CXXFLAGS) $(OMP_FLAGS)

$(TARGET): $(OBJ)
	$(CXX) -o $@ $^ $(CXXFLAGS) $(SEQ_FLAGS)

$(TARGET_OMP): $(OBJ_OMP)
	$(CXX) -o $@ $^ $(CXXFLAGS) $(OMP_FLAGS)

# Rebuild the objects whose headers have changed.
-include $(OBJ:.o=.d) $(OBJ_OMP:.o=.d)

.PHONY: all omp both clean
clean:
	rm -rf $(BDIR) $(TARGET) $(TARGET_OMP)
