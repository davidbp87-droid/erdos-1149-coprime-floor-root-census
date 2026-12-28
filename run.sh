#!/bin/sh
set -e
cd "$(dirname "$0")"
gcc -O2 -o census1149 census1149.c -lm
nice -n 10 ./census1149 10000 > census_small.log
# every checkpoint in the small run must appear identically in census.log
grep 'count=' census_small.log | sed 's/ ratio=.*//' > small.txt
grep 'count=' census.log | sed 's/ ratio=.*//' > full.txt
while IFS= read -r line; do grep -qxF "$line" full.txt; done < small.txt
echo "small-run checkpoints match census.log"
python3 verify.py
echo "ALL CHECKS PASS"
