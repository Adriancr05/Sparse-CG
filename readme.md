# Efficient Sparse Linear Solvers on GPUs

Conjugate gradient solver for sparse linear systems, written in C++20 with a sequential and an OpenMP version. Matrices are stored in CSR (Compressed Sparse Row) format and read from [Matrix Market](https://math.nist.gov/MatrixMarket/formats.html) files.

This is the CPU prototype of my Bachelor's Thesis in Computer Engineering at the University of La Laguna: *Efficient Sparse Linear Solvers on GPUs: Automatic Configuration Selection for Time and Energy*.

## Build

Requires `make` and a C++20 compiler.

```bash
make          # sequential version: ./sparse-cg
make omp      # OpenMP version:     ./sparse-cg-omp
make both     # both versions
make clean    # remove build files and executables
```

On macOS, Apple Clang does not support `-fopenmp`, so the OpenMP version needs GCC from Homebrew (adjust the version number to yours):

```bash
brew install gcc
make both CXX=g++-16
```

Run `make clean` before switching compilers.

## Usage

Download the test matrices from the [SuiteSparse Matrix Collection](https://sparse.tamu.edu/) into `tests/`, then run the solver:

```bash
./tools/download_matrices.sh
./sparse-cg tests/thermal1.mtx
OMP_NUM_THREADS=8 ./sparse-cg-omp tests/thermal1.mtx
```

```
./sparse-cg matrix.mtx [tolerance] [max_iterations]
```

| Argument | Default | Description |
|---|---|---|
| `matrix.mtx` | | Symmetric positive definite matrix (`coordinate real symmetric`) |
| `tolerance` | `1e-8` | Relative residual at which the solver stops |
| `max_iterations` | `20000` | Maximum number of iterations |

Example output:

```
Rows: 82654  Nonzeros: 574458
Iterations: 1345 (converged)
True residual: 9.66279e-09
Maximum error: 2.61948e-07
Time: 1.16571 s
```

To check the result, the program builds `b = A * (1, ..., 1)`, so the exact solution is all ones. The true residual is recomputed from `b - A * x`, and the maximum error is the largest difference from 1. The residual of each iteration is saved to `results/residuals.csv`.

## Results

Measured on an Intel Core i7-10700K (8 cores, 16 threads) with macOS and a tolerance of `1e-8`.

### Convergence

![Relative residual of each iteration for thermal1](results/convergence.png)

Relative residual for `thermal1` with the sequential version (Apple Clang). The peak near iteration 450 is expected: conjugate gradient reduces the A-norm of the error at every step, but not necessarily the residual.

### OpenMP speedup

![Speedup with 1 to 16 threads for three matrices](results/speedup.png)

Speedup over the OpenMP version (GCC 16) with one thread, using the median of 5 runs. Both axes are logarithmic.

| Matrix | Rows | Nonzeros | 1 thread | 8 threads | Speedup |
|---|---|---|---|---|---|
| 1138_bus | 1,138 | 4,054 | 0.016 s | 0.273 s | 0.06x |
| thermal1 | 82,654 | 574,458 | 1.10 s | 0.42 s | 2.62x |
| G2_circuit | 150,102 | 726,674 | 5.30 s | 2.25 s | 2.35x |

- The two large matrices barely improve beyond 4 threads, and 16 threads are slower than 8. The likely cause is memory bandwidth, which all the threads share.
- `1138_bus` is so small that coordinating the threads takes longer than the computation itself.

### Reproducing the results

```bash
python3 -m venv .venv
.venv/bin/pip install matplotlib

# Convergence of one matrix
./sparse-cg tests/thermal1.mtx
.venv/bin/python tools/plot.py

# Speedup (takes about 2 minutes, close other programs first)
./tools/benchmark.sh
.venv/bin/python tools/plot_speedup.py
```

`benchmark.sh` does not overwrite an existing `results/benchmark.csv`: move it first, or pass another name with `./tools/benchmark.sh 5 other.csv` (`plot_speedup.py` always reads `results/benchmark.csv`).

## Project structure

```
.
├── include
│   ├── csr_matrix.h             # CSR structure and Matrix Market reader
│   ├── vector_ops.h             # Sparse matrix-vector product and dot product
│   └── solver.h                 # Conjugate gradient solver
├── src                          # Implementations (.cc) and main.cc
├── tools
│   ├── download_matrices.sh     # Downloads the test matrices
│   ├── benchmark.sh             # Measures the time with 1 to 16 threads
│   ├── plot.py                  # Convergence plot
│   └── plot_speedup.py          # Speedup plot
├── results
│   ├── benchmark.csv            # Time of each run
│   ├── convergence.png
│   └── speedup.png
├── tests                        # Test matrices (.mtx; downloaded, not in the repository)
├── makefile
└── readme.md
```

## Future work

- GPU version with CUDA
- Preconditioners
- Mixed precision
- Automatic selection of the configuration according to time and energy
- Demonstration: temperature of a brake disc

## Author

Adrián Castro Rodríguez, University of La Laguna
