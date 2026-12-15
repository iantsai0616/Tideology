/**
 * Author: Tideology
 * Description: minPlus(a, b): c[k] = $\min_{i+j=k}$ a[i] + b[j] for convex a (a[i+1] - a[i] nondecreasing), any b;
 *  the best j is monotone in k. Both convex: merge the two difference arrays, O(N+M).
 * Time: O((N + M) \log (N + M))
 * Status: stress-tested
 */
#pragma once

vector<ll> minPlus(const vector<ll>& a, const vector<ll>& b){
  int n = sz(a), m = sz(b);
  if(!n || !m) return {};
  vector<ll> c(n + m - 1, LLONG_MAX);
  auto rec = [&](auto&& self, int l, int r, int x, int y){
    if(l > r) return;
    int k = (l + r) / 2, o = max(x, k - n + 1);
    rep(j, o, min(y, k) + 1)
      if(a[k-j] + b[j] < c[k]) c[k] = a[k-j] + b[j], o = j;
    self(self, l, k - 1, x, o), self(self, k + 1, r, o, y);
  };
  rec(rec, 0, n + m - 2, 0, m - 1);
  return c;
} // a54d2a
