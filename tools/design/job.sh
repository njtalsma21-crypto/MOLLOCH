#!/bin/sh
# shares of the pictures, on a machine of their own: job.sh OUT NAME...  (the list: jobs.txt; which ones a push renders: now.txt; joined by join.py)
set -e
cd "$(dirname "$0")"; mkdir -p "$1"; out=$1; shift
for want in "$@"; do grep "^$want " jobs.txt | while read -r name pct spp what x y w h rest; do python3 -W ignore scene.py "$out" "$pct" "$spp" "$what" $x $y $w $h "_$name" | grep -vE "^Fra|^$" | tail -2; done; done
