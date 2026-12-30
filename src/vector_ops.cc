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
 * @file vector_ops.cc
 * @brief Sparse matrix-vector product and dot product.
 */

#include "../include/vector_ops.h"

// y = A * x
void spmv(const CSR& A, const std::vector<double>& x, std::vector<double>& y) {
  #pragma omp parallel for
  for (int i = 0; i < A.rows; i++) {
    double sum = 0.0;
    for (int k = A.row_ptr[i]; k < A.row_ptr[i + 1]; k++) sum += A.val[k] * x[A.col[k]];
    y[i] = sum;
  }
}

// Returns the dot product of a and b.
double dot_product(const std::vector<double>& a, const std::vector<double>& b) {
  double sum = 0.0;
  #pragma omp parallel for reduction(+ : sum)
  for (size_t i = 0; i < a.size(); i++) sum += a[i] * b[i];
  return sum;
}
