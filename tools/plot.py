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
# @file plot.py
# @brief Plots the convergence of the solver from its residual history.

import csv
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

with open("results/residuals.csv") as f:
    rows = list(csv.DictReader(f))

plt.figure(figsize=(8, 4.5))
plt.semilogy([int(r["iteration"]) for r in rows], [float(r["residual"]) for r in rows])
plt.xlabel("Iteration")
plt.ylabel("Relative residual ||r|| / ||b||")
plt.title("Conjugate gradient convergence")
plt.grid(alpha=0.3)
plt.tight_layout()
plt.savefig("results/convergence.png", dpi=200)
