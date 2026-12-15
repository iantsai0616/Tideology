set -o pipefail # itr prints the reason on stderr
for f in gen sol itr; do g++ -O2 $f.cpp -o $f || exit; done
mkfifo p || exit
trap 'rm -f p' EXIT
for ((i=1;;i++)); do
  echo $i; ./gen $i > in
  timeout 2 ./sol < p | ./itr in > p || break
done
