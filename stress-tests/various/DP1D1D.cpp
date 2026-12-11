#include "../utilities/template.h"
#include "../../content/various/DP1D1D.h"

int main(){
  mt19937 rng(7);
  rep(it, 0, 20000){
    int n = rng()%30+1, ty = rng()%3; vector<ll> x(n + 1), f(n + 2);
    rep(i, 1, n + 1) x[i] = x[i-1] + rng()%10;
    ll d = 0; rep(i, 1, n + 2) d += rng()%7, f[i] = f[i-1] + d; // convex f
    ll c = rng()%50;
    auto w = [&](int j, int i) -> ll {
      if(ty == 0) return f[i - j];
      if(ty == 1) return (x[i] - x[j]) * (x[i] - x[j]) + c;
      return f[i - j] + (x[i] - x[j]);
    };
    ll dp0 = (ll)(rng()%100) - 50;
    auto dp = dp1D1D(n, dp0, w);
    vector<ll> b(n + 1, LLONG_MAX); b[0] = dp0;
    rep(i, 1, n + 1) rep(j, 0, i) b[i] = min(b[i], b[j] + w(j, i));
    assert(dp == b);
  }
  cout << "Tests passed!\n";
}
