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
 * @file solver.cc
 * @brief Conjugate gradient solver.
 */

#include "../include/solver.h"

// Solves Ax = b starting from the initial guess in x, which is overwritten with the solution.
// Returns the relative residual ||r|| / ||b|| of each iteration.
std::vector<double> conjugate_gradient(const CSR& A, const std::vector<double>& b, std::vector<double>& x, double tol, int max_iter) {
  const double norm_b = std::sqrt(dot_product(b, b));
  if (norm_b == 0) {   // the solution of Ax = 0 is x = 0
    x.assign(A.rows, 0.0);
    return {0.0};
  }

  // Initial residual: r = b - A * x
  std::vector<double> r(A.rows), Ap(A.rows);
  spmv(A, x, Ap);
  #pragma omp parallel for
  for (int i = 0; i < A.rows; i++) r[i] = b[i] - Ap[i];
  std::vector<double> p = r;
  double rr = dot_product(r, r);
  std::vector<double> history{std::sqrt(rr) / norm_b};

  for (int it = 0; it < max_iter && history.back() > tol; it++) {
    spmv(A, p, Ap);
    const double pAp = dot_product(p, Ap);
    if (pAp <= 0) throw std::runtime_error("The matrix is not positive definite");
    const double alpha = rr / pAp;
    #pragma omp parallel for
    for (int i = 0; i < A.rows; i++) { x[i] += alpha * p[i]; r[i] -= alpha * Ap[i]; }
    const double rr_new = dot_product(r, r);
    const double beta = rr_new / rr;
    #pragma omp parallel for
    for (int i = 0; i < A.rows; i++) p[i] = r[i] + beta * p[i];
    rr = rr_new;
    history.push_back(std::sqrt(rr) / norm_b);
  }
  return history;
}
