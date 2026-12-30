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
 * @file vector_ops.h
 * @brief Sparse matrix-vector product and dot product.
 */

#ifndef VECTOR_OPS_H
#define VECTOR_OPS_H

#include "csr_matrix.h"

void spmv(const CSR&, const std::vector<double>&, std::vector<double>&);
double dot_product(const std::vector<double>&, const std::vector<double>&);

#endif   // VECTOR_OPS_H
