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
 * @file csr_matrix.cc
 * @brief Sparse matrix in CSR format and Matrix Market reader.
 */

#include "../include/csr_matrix.h"

// Reads a Matrix Market file (real, symmetric) and converts it to CSR.
CSR read_mtx(const std::string& path) {
  std::ifstream in(path);
  if (!in) throw std::runtime_error("Cannot open " + path);
  std::string line;
  std::getline(in, line);
  if (line.find("coordinate real symmetric") == std::string::npos)
    throw std::runtime_error("The matrix must be 'coordinate real symmetric'");
  while (std::getline(in, line) && line[0] == '%') {}

  int rows, cols, entries;
  std::istringstream(line) >> rows >> cols >> entries;
  std::vector<int> I(entries), J(entries);
  std::vector<double> V(entries);
  CSR A;
  A.rows = rows;
  A.row_ptr.assign(rows + 1, 0);
  for (int i = 0; i < entries; i++) {
    if (!(in >> I[i] >> J[i] >> V[i])) throw std::runtime_error("Incomplete file");
    I[i]--; J[i]--;
    A.row_ptr[I[i] + 1]++;
    if (I[i] != J[i]) A.row_ptr[J[i] + 1]++;
  }
  for (int i = 0; i < rows; i++) A.row_ptr[i + 1] += A.row_ptr[i];

  A.col.resize(A.row_ptr[rows]);
  A.val.resize(A.row_ptr[rows]);
  std::vector<int> next(A.row_ptr.begin(), A.row_ptr.end() - 1);
  for (int k = 0; k < entries; k++) {
    A.col[next[I[k]]] = J[k]; A.val[next[I[k]]++] = V[k];
    if (I[k] != J[k]) { A.col[next[J[k]]] = I[k]; A.val[next[J[k]]++] = V[k]; }
  }
  return A;
}
