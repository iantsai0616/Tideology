#!/usr/bin/env bash
set -e
for f in gen good bad; do g++ -std=gnu++20 -O2 $f.cpp -o $f; done
i=1
while :; do
  ./gen $i > in
  timeout 10 ./good < in > out1
  timeout 2 ./bad < in > out2
  diff out1 out2
  ((++i))
done
