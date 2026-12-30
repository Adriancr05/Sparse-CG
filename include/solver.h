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
 * @file solver.h
 * @brief Conjugate gradient solver.
 */

#ifndef SOLVER_H
#define SOLVER_H

#include <cmath>
#include <stdexcept>

#include "vector_ops.h"

std::vector<double> conjugate_gradient(const CSR&, const std::vector<double>&, std::vector<double>&, double, int);

#endif   // SOLVER_H
