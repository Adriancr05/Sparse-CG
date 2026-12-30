#!/usr/bin/env bash
#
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
# @file benchmark.sh
# @brief Measures the OpenMP solver with different numbers of threads.
#
# Usage (from the project root): ./tools/benchmark.sh [runs] [output.csv]

set -euo pipefail

RUNS="${1:-5}"
OUTPUT="${2:-results/benchmark.csv}"
SOLVER="$PWD/sparse-cg-omp"
MATRICES=(1138_bus thermal1 G2_circuit)
THREADS=(1 2 4 8 16)

fail() { echo "Error: $*" >&2; exit 1; }

# Check everything before starting, so that it does not fail halfway.
[[ "$RUNS" =~ ^[1-9][0-9]*$ ]] || fail "runs must be a positive integer, not '$RUNS'"
[[ -x "$SOLVER" ]] || fail "sparse-cg-omp not found, build it with 'make omp'"
[[ ! -e "$OUTPUT" ]] || fail "$OUTPUT already exists, move it or choose another name"
for matrix in "${MATRICES[@]}"; do
  [[ -f "tests/$matrix.mtx" ]] || fail "tests/$matrix.mtx not found, run ./tools/download_matrices.sh"
done

# The solver writes results/residuals.csv in the current directory: run it in a
# temporary one to keep the file of the project.
tmp="$(mktemp -d)"
trap 'rm -rf "$tmp"' EXIT

mkdir -p "$(dirname "$OUTPUT")"
echo "matrix,threads,run,iterations,time" > "$OUTPUT"

# Runs go in the outer loop so that a temporary slowdown of the computer
# does not affect all the measurements of the same case.
for ((run = 1; run <= RUNS; run++)); do
  for matrix in "${MATRICES[@]}"; do
    path="$PWD/tests/$matrix.mtx"
    for threads in "${THREADS[@]}"; do
      result="$(cd "$tmp" && OMP_NUM_THREADS="$threads" "$SOLVER" "$path")"
      [[ "$result" == *"(converged)"* ]] || fail "$matrix did not converge with $threads threads"

      iterations="$(awk '/^Iterations:/ {print $2}' <<< "$result")"
      time="$(awk '/^Time:/ {print $2}' <<< "$result")"
      echo "$matrix,$threads,$run,$iterations,$time" >> "$OUTPUT"
      echo "[run $run/$RUNS] $matrix, $threads threads: $time s"
    done
  done
done

echo "Done. Results in $OUTPUT"
