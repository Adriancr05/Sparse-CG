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
 * @file csr_matrix.h
 * @brief Sparse matrix in CSR format and Matrix Market reader.
 */

#ifndef CSR_MATRIX_H
#define CSR_MATRIX_H

#include <string>
#include <vector>
#include <sstream>
#include <fstream>
#include <stdexcept>

// Square sparse matrix in CSR (Compressed Sparse Row) format.
struct CSR {
  int rows = 0;
  std::vector<int> row_ptr;   // positions of row i
  std::vector<int> col;       // column of each value
  std::vector<double> val;    // nonzero values
};

CSR read_mtx(const std::string&);

#endif   // CSR_MATRIX_H
