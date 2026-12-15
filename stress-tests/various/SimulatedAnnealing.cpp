#include <cassert>
#include "../utilities/template.h"

int main(){
  double ans = 0, nw = 100, expected = 0;
  mt19937 rnd(10), ref(10);
  // The printed skeleton belongs inside the solver.
  #include "../../content/various/SimulatedAnnealing.h"
  double t = 100000;
  rep(i, 0, 1000000){
    double u = double(ref() % 1000000000) / 1000000000;
    if(log(u) <= (expected - nw) / t) expected = nw;
    t *= 0.99995;
  }
  assert(ans == expected && factor == t && rnd == ref);
  cout << "Tests passed!\n";
}
