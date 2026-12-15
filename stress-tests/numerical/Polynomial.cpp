#include "../utilities/template.h"

#include "../../content/numerical/PolyInterpolate.h"
#include "../../content/numerical/Polynomial.h"
#include "../../content/numerical/PolyRoots.h"

bool eq(double a, double b){ return abs(a-b) < 1e-7; }

int main(){
  Poly p{{-2, -1, 1}};
  assert(eq(p(2), 0) && eq(p(-1), 0));
  Poly q = p; q.diff();
  assert(sz(q.a) == 2 && eq(q.a[0], -1) && eq(q.a[1], 2));
  q = p; q.divroot(2);
  assert(sz(q.a) == 2 && eq(q.a[0], 1) && eq(q.a[1], 1));
  mt19937 rng(123);
  rep(n, 1, 15) rep(it, 0, 1000){
    vd coef(n), x(n), y(n);
    for(double &v : coef) v = (int)(rng()%11)-5;
    Poly f{coef};
    rep(i, 0, n) x[i] = i-n/2.0, y[i] = f(x[i]);
    auto got = interpolate(x, y, n);
    rep(i, 0, n) assert(eq(got[i], coef[i]));
  }
  auto roots = polyRoots(Poly{{0, 0, 1}}, -1, 1);
  assert(sz(roots) == 1 && eq(roots[0], 0));
  roots = polyRoots(Poly{{-10, 1}}, -1, 1);
  assert(roots.empty());
  roots = polyRoots(Poly{{2, -3, 0, 1}}, -10, 10);
  sort(all(roots));
  assert(sz(roots) == 2 && eq(roots[0], -2) && eq(roots[1], 1));
  roots = polyRoots({{0,0,-1,1}},-3,4);
  assert(sz(roots)==2 && eq(roots[0],0) && eq(roots[1],1));
  rep(it,0,5000){
    double s = pow(10., int(rng()%81)-40);
    double a = int(rng()%19)-9, b = a + rng()%7;
    auto r = polyRoots(Poly{{a*b*s,-(a+b)*s,s}},-10,20);
    assert(sz(r)==1+(a!=b) && eq(r.front(),a) && eq(r.back(),b));
    r = polyRoots(Poly{{-2*s,0,s}},-10,10);
    assert(sz(r)==2 && eq(r[0],-sqrt(2.)) && eq(r[1],sqrt(2.)));
  }
  cout << "Tests passed!\n";
}
