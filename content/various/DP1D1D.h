/**
 * Author: Tideology
 * Description: dp[i] = $\min_{j<i}$ dp[j] + w(j, i) for i in [1, n], dp[0] given, when
 *  $w(a,c)+w(b,d) \le w(a,d)+w(b,c)$ for $a \le b \le c \le d$ (e.g.\ $f(i-j)$ with $f$ convex):
 *  a later j wins a suffix of the columns, kept as a deque of (j, first column).
 * Usage: auto dp = dp1D1D(n, 0, w); // ll w(int j, int i)
 * Time: O(N \log N)
 * Status: stress-tested
 */
#pragma once

template<class W> vector<ll> dp1D1D(int n, ll dp0, W w){
  vector<ll> dp(n + 1); dp[0] = dp0;
  auto f = [&](int j, int i){ return dp[j] + w(j, i); };
  deque<pii> q{{0, 1}}; // (j, first column it wins)
  rep(i, 1, n + 1){
    while(sz(q) > 1 && q[1].second <= i) q.pop_front();
    dp[i] = f(q[0].first, i);
    while(sz(q) > 1){
      auto [j, s] = q.back();
      if(f(i, s) > f(j, s)) break;
      q.pop_back();
    }
    auto [j, s] = q.back();
    int lo = max(s, i + 1), hi = n + 1;
    while(lo < hi){
      int m = (lo + hi) / 2;
      f(i, m) <= f(j, m) ? hi = m : lo = m + 1;
    }
    if(lo <= n) q.push_back({i, lo});
  }
  return dp;
} // 890283
