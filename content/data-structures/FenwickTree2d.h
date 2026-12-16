/**
 * Description: Offline compressed 2D Fenwick tree for point-add/prefix-sum.
 *  Register all possible update points first. Compress x to [0,n); y arbitrary.
 *  query(x,y) sums points with both coordinates strictly smaller. Needs BIT from FenwickSearch.h.
 * Usage: FT2 ft(n, points); ft.update(x, y, delta); ft.query(x, y);
 * Time: $O(\log^2 N)$ per op, $O(N\log N)$ space for $N=n+|points|$
 * Status: stress-tested
 */
#pragma once

#include "FenwickSearch.h"

struct FT2{
  vector<vi> ys;
  vector<BIT> ft;
  FT2(int n, const vector<pii> &points): ys(n){
    for(auto [x, y] : points)
      for(; x < n; x |= x + 1) ys[x].pb(y);
    for(vi &v : ys){
      sort(all(v));
      v.erase(unique(all(v)), v.end());
      ft.emplace_back(sz(v));
    }
  }
  int ind(int x, int y){
    return lower_bound(all(ys[x]), y) - ys[x].begin();
  }
  void update(int x, int y, ll dif){
    for(; x < sz(ys); x |= x + 1) ft[x].add(ind(x, y), dif);
  }
  ll query(int x, int y){
    ll ans = 0;
    for(; x; x &= x - 1) ans += ft[x - 1].sum(ind(x - 1, y));
    return ans;
  }
};
