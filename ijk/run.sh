#!/bin/sh
set -eu
cd "$(dirname "$0")"
out=${1:-../build/ijk-$(date +%Y%m%d-%H%M%S)}
mkdir -p "$(dirname "$out")"
mkdir "$out"
python3 certificate.py
for stage in 1 2 3 4; do
    clang++ -std=c++17 -O3 -DSTAGE=$stage solver.cpp -o "$out/stage$stage"
done
run_city(){
    name=$1
    file=inputs/$name.txt
    "$out/stage$2" "$out/$name.seed" "$3" "$4" < "$file"
    "$out/stage3" "$out/$name.second" "$5" 85000 "$out/$name.seed" < "$file"
    "$out/stage3" "$out/$name.third" "$6" 85000 "$out/$name.second" < "$file"
    "$out/stage3" "$out/$name.initial" "$7" "$8" "$out/$name.third" < "$file"
    "$out/stage3" "$out/$name.blockseed" 4 "$9" "$out/$name.initial" < "$file"
    "$out/stage4" "$out/${name}_solution.txt" 9 "${10}" "$out/$name.blockseed" < "$file"
    cmp "$out/${name}_solution.txt" "solutions/${name}_solution.txt"
}
run_city j 1 8 16000 1 10 16 500 97500 15500 2>"$out/j.log" &
pid=$!
run_city k 2 2 75000 14 0 9 60000 16500 47500 2>"$out/k.log"
wait "$pid"
echo "Verified identical routes in $out"
