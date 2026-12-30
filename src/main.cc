/**
 * University of La Laguna
 * School of Engineering and Technology
 * Bachelor's Degree in Computer Engineering
 * Bachelor's Thesis
 *
 * Efficient Sparse Linear Solvers on GPUs:
 * Automatic Configuration Selection for Time and Energy
 *
 * @author Adrián Castro Rodríguez
 * @since Dec 30 2026
 *
 * @file main.cc
 * @brief Command-line program that solves a system and checks the result.
 *
 * Usage: ./sparse-cg matrix.mtx [tolerance] [max_iterations]
 */

#include <cmath>
#include <string>
#include <vector>
#include <chrono>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <exception>
#include <stdexcept>
#include <filesystem>

#include "../include/solver.h"

struct Options {
  std::string matrix_path;
  double tol = 1e-8;
  int max_iter = 20000;
};

// Reads the command line arguments. Throws if any of them is not valid.
Options parse_args(int argc, char** argv) {
  if (argc < 2 || argc > 4)
    throw std::invalid_argument("Usage: " + std::string(argv[0]) + " matrix.mtx [tolerance] [max_iterations]");
  Options opt;
  opt.matrix_path = argv[1];
  if (argc > 2) {
    const std::string arg = argv[2];
    size_t used = 0;
    try { opt.tol = std::stod(arg, &used); } catch (const std::logic_error&) { used = 0; }
    if (used == 0 || used != arg.size() || !std::isfinite(opt.tol) || opt.tol <= 0)
      throw std::invalid_argument("The tolerance must be a positive number, not '" + arg + "'");
  }
  if (argc > 3) {
    const std::string arg = argv[3];
    size_t used = 0;
    try { opt.max_iter = std::stoi(arg, &used); } catch (const std::logic_error&) { used = 0; }
    if (used == 0 || used != arg.size() || opt.max_iter <= 0)
      throw std::invalid_argument("The maximum iterations must be a positive integer, not '" + arg + "'");
  }
  return opt;
}

// Saves the relative residual of each iteration to a CSV file.
void save_residuals(const std::string& path, const std::vector<double>& history) {
  std::ofstream out(path);
  if (!out) throw std::runtime_error("Cannot write " + path);
  out << "iteration,residual\n";
  for (size_t i = 0; i < history.size(); i++) out << i << ',' << history[i] << '\n';
}

// Solves a system whose exact solution is all ones, prints a summary and saves the residuals.
int main(int argc, char** argv) try {
  const Options opt = parse_args(argc, argv);

  const CSR A = read_mtx(opt.matrix_path);
  std::vector<double> ones(A.rows, 1.0), b(A.rows), x(A.rows, 0.0), Ax(A.rows);
  spmv(A, ones, b);

  const auto t0 = std::chrono::steady_clock::now();
  const std::vector<double> history = conjugate_gradient(A, b, x, opt.tol, opt.max_iter);
  const std::chrono::duration<double> time = std::chrono::steady_clock::now() - t0;

  // Independent check: recompute ||b - A x|| and compare with the exact solution.
  spmv(A, x, Ax);
  double res = 0.0, err = 0.0;
  for (int i = 0; i < A.rows; i++) {
    res += (b[i] - Ax[i]) * (b[i] - Ax[i]);
    err = std::max(err, std::abs(x[i] - 1.0));
  }
  std::cout << "Rows: " << A.rows << "  Nonzeros: " << A.val.size()
            << "\nIterations: " << history.size() - 1
            << (history.back() <= opt.tol ? " (converged)" : " (NOT converged)")
            << "\nTrue residual: " << std::sqrt(res / dot_product(b, b))
            << "\nMaximum error: " << err << "\nTime: " << time.count() << " s\n";

  std::filesystem::create_directories("results");
  save_residuals("results/residuals.csv", history);
  return 0;
} catch (const std::exception& exception) {
  std::cerr << "Error: " << exception.what() << '\n';
  return 1;
}
