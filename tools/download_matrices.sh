#!/usr/bin/env bash
#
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
# @file download_matrices.sh
# @brief Downloads the SuiteSparse test matrices into tests/.
#
# Usage (from the project root): ./tools/download_matrices.sh

set -euo pipefail

BASE_URL="https://sparse.tamu.edu/MM"
DEST="tests"
MATRICES=(
  HB/nos4
  HB/bcsstk01
  HB/1138_bus
  Schmid/thermal1
  AMD/G2_circuit
  Schmid/thermal2
  GHS_psdef/bmwcra_1
)

mkdir -p "$DEST"
tmp="$(mktemp -d "$DEST/.matrices.XXXXXX")"
trap 'rm -rf "$tmp"' EXIT

for matrix in "${MATRICES[@]}"; do
  name="${matrix##*/}"

  if [[ -f "$DEST/$name.mtx" ]]; then
    echo "$name: already downloaded"
    continue
  fi

  echo "$name: downloading..."
  curl -fL --progress-bar -o "$tmp/$name.tar.gz" "$BASE_URL/$matrix.tar.gz"
  tar -xzf "$tmp/$name.tar.gz" -C "$tmp"
  mv "$tmp/$name/$name.mtx" "$DEST/"
  rm -rf "${tmp:?}/$name" "$tmp/$name.tar.gz"
done

echo "Done. Matrices in $DEST/"
