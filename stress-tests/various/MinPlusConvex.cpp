#include "../utilities/template.h"
#include "../../content/various/MinPlusConvex.h"

int main(){
  assert(minPlus({}, {}).empty());
  assert(minPlus({1}, {}).empty());
  mt19937 rng(9);
  rep(it, 0, 50000){
    int n = rng()%12+1, m = rng()%12+1, R = rng()%2 ? 3 : 1000;
    vector<ll> a(n), b(m); ll d = (ll)(rng()%2*R) - R;
    a[0] = (ll)(rng()%R) - R/2;
    rep(i, 1, n) d += rng()%(R/2+1), a[i] = a[i-1] + d;
    for(ll& v : b) v = (ll)(rng()%R) - R/2;
    if(rng()%4 == 0) a.assign(n, (ll)(rng()%R)); // constant a
    vector<ll> c(n + m - 1, LLONG_MAX);
    rep(i, 0, n) rep(j, 0, m) c[i+j] = min(c[i+j], a[i] + b[j]);
    assert(minPlus(a, b) == c);
  }
  cout << "Tests passed!\n";
}
