#include "../utilities/template.h"

#include "../../content/numerical/GoldenSectionSearch.h"

double f(double x){ return (x-3.25)*(x-3.25)+7; }

int main(){
  mt19937 rng(42);
  rep(i,0,10000){
    double center = (int)rng() * 1e4;
    double want = center + int(rng()%2001) - 1000;
    auto f = [=](double x){ return abs(x-want); };
    assert(f(gss(center-1000, center+1000, f)) < 0.02);
  }
  assert(abs(gss(-1000, 1000, f)-3.25) < 1e-6);
  cout << "Tests passed!\n";
}
