/**
 * Author: Mårten Wiman
 * License: CC0
 * Source: Pisinger 1999, "Linear Time Algorithms for Knapsack Problems with Bounded Weights"
 * Description: knapsack(w, t) = max subset sum $\le t$; integer $w_i \ge 0$, $t \ge 0$.
 * Time: O(N \max(w_i))
 * Status: Tested on kattis:eavesdropperevasion, stress-tested
 */
#pragma once

int knapsack(const vi& w, int t){
  int a = 0, b = 0, x;
  while(b < sz(w) && w[b] <= t - a) a += w[b++];
  if(b == sz(w)) return a;
  int m = *max_element(all(w));
  vi u, v(2*m, -1);
  v[m-(t-a)] = b;
  rep(i, b, sz(w)){
    u = v;
    rep(y, 0, m) v[y+w[i]] = max(v[y+w[i]], u[y]);
    for(x = 2*m; --x > m;) rep(j, max<int>(0, u[x]), v[x])
      v[x-w[j]] = max(v[x-w[j]], j);
  }
  for(a = t; v[m-(t-a)] < 0; a--) ;
  return a;
}
