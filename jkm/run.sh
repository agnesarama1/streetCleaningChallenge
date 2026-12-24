#!/bin/sh
set -eu
cd "$(dirname "$0")"
out=${1:-../build/m-$(date +%Y%m%d-%H%M%S)}
mkdir -p "$(dirname "$out")"
mkdir "$out"
for n in 2 3 4 5 6 7; do
  clang++ -O3 -std=c++17 -DSTAGE=$n solver.cpp -o "$out/s$n"
done
"$out/s2" "$out/first" 8 20500 <inputs/m.txt 2>"$out/first.log"
"$out/s3" "$out/second" 4 25000 "$out/first" <inputs/m.txt 2>"$out/second.log"
"$out/s4" "$out/third" 4 21000 "$out/second" <inputs/m.txt 2>"$out/third.log"
"$out/s5" "$out/fourth" 8 27500 "$out/third" <inputs/m.txt 2>"$out/fourth.log"
"$out/s6" "$out/fifth" 2 4000 "$out/fourth" <inputs/m.txt 2>"$out/fifth.log"
"$out/s6" "$out/sixth" 4 7500 "$out/fifth" <inputs/m.txt 2>"$out/sixth.log"
"$out/s5" "$out/seventh" 14 23000 "$out/sixth" <inputs/m.txt 2>"$out/seventh.log"
"$out/s7" "$out/m_solution.txt" 0 15500 "$out/seventh" <inputs/m.txt 2>"$out/final.log"
cmp "$out/m_solution.txt" solutions/m_solution.txt
echo "Verified m_solution.txt"
