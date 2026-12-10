#!/usr/bin/env bash
# =====================================================================
#  STRESS TEST: run sol and brute on many random inputs until they disagree.
#
#  Usage (in this folder, or copy the 4 files next to your solution):
#     ./stress.sh            # 1000 tests
#     ./stress.sh 5000       # 5000 tests
#
#  Files:
#     gen.cpp    prints ONE random small input; gets the test number as its seed (argv[1])
#     sol.cpp    your fast solution
#     brute.cpp  a slow but obviously correct solution
#  On the first difference it prints the input and both outputs, and keeps it in `in.txt`.
# =====================================================================
set -e
cd "$(dirname "$0")"
TESTS=${1:-1000}
FLAGS="-std=c++17 -O2"
for p in gen sol brute; do
  g++ $FLAGS -o "$p" "$p.cpp" || { echo "compile error in $p.cpp"; exit 1; }
done
for ((i = 1; i <= TESTS; i++)); do
  ./gen "$i" > in.txt
  ./sol < in.txt > out_sol.txt || { echo "sol crashed on test $i:"; cat in.txt; exit 1; }
  ./brute < in.txt > out_brute.txt
  if ! diff -bq out_sol.txt out_brute.txt > /dev/null; then
    echo "MISMATCH on test $i"
    echo "--- input ---";  cat in.txt
    echo "--- sol ---";    cat out_sol.txt
    echo "--- brute ---";  cat out_brute.txt
    exit 1
  fi
done
echo "all $TESTS tests passed"
rm -f in.txt out_sol.txt out_brute.txt
