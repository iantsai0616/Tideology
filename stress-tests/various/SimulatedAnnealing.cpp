#include "../utilities/template.h"
#include "../../content/various/SimulatedAnnealing.h"
int main(){
  mt19937 rng(10), ref = rng;
  rep(i, 1, 100000){
    assert(acceptMove(i, i-1, 1, rng));
    double u = uniform_real_distribution<>(0, 1)(ref);
    assert(acceptMove(0, i, 1e4, rng) == (log(u) < -i/1e4));
  }
  cout << "Tests passed!\n";
}
