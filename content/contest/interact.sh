#!/usr/bin/env bash
set -eo pipefail
for f in gen sol itr; do
  g++ -std=gnu++20 -O2 $f.cpp -o $f
done
d=$(mktemp -d)
trap 'rm -f "$d/p"; rmdir "$d"' EXIT
mkfifo "$d/p"
for ((i=1;;i++)); do
  echo $i; ./gen $i > in
  timeout 2 ./sol < "$d/p" | timeout 3 ./itr in > "$d/p"
done
