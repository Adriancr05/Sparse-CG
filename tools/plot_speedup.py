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
# @file plot_speedup.py
# @brief Plots the OpenMP speedup from the measurements of benchmark.sh.
#
# Usage (from the project root): python3 tools/plot_speedup.py

import csv
from collections import defaultdict
from statistics import median

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

# One color and marker per matrix, distinguishable with color blindness.
COLORS = ["#257de0", "#f47230", "#00b894", "#f2a600", "#ee7fac", "#008a17"]
MARKERS = ["o", "s", "D", "^", "v", "P"]

# times[matrix][threads] = list with the time of each run
times = defaultdict(lambda: defaultdict(list))
with open("results/benchmark.csv") as f:
    for row in csv.DictReader(f):
        times[row["matrix"]][int(row["threads"])].append(float(row["time"]))

all_threads = sorted({n for by_threads in times.values() for n in by_threads})

plt.figure(figsize=(8, 4.5))
plt.plot(all_threads, all_threads, "--", color="gray", label="Ideal")

for i, (matrix, by_threads) in enumerate(times.items()):
    threads = sorted(by_threads)
    base = median(by_threads[1])
    speedup = [base / median(by_threads[n]) for n in threads]
    plt.plot(threads, speedup, color=COLORS[i], marker=MARKERS[i],
             linewidth=2, markersize=7, label=matrix)
    print(matrix, " ".join(f"{n}:{s:.2f}x" for n, s in zip(threads, speedup)))

# Both axes in log2: the ideal speedup is a straight line, and values below 1
# (slower than one thread) are as visible as values above 1.
plt.xscale("log", base=2)
plt.yscale("log", base=2)
plt.xticks(all_threads, all_threads)
plt.gca().yaxis.set_major_formatter(lambda y, _: f"{y:g}")
plt.axhline(1, color="gray", linewidth=0.8)

plt.xlabel("Threads")
plt.ylabel("Speedup T(1) / T(n)")
plt.title("OpenMP speedup")
plt.grid(alpha=0.3)
plt.legend()
plt.tight_layout()
plt.savefig("results/speedup.png", dpi=200)
