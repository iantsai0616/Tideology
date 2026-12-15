/**
 * Author: Tideology
 * Source: baluteshih cplibrary, Tree/all\_direction\_composition.hpp
 * Description: Rerooting DP. For every root $r$ computes
 * $f(r) = val_r + \sum_{v \sim r} (f_r(v) + e_{rv})$, where $f_r(v)$ is the same value on the
 * subtree of $v$ when $r$ is the root. T needs T() as identity, T+T (associative, commutative)
 * and T+E (pass a subtree value up through an edge). Each $e_{uv}$ carries v to u.
 * Usage: g[u].pb({v, e}), g[v].pb({u, e}); vector<T> ans = reroot(g, val);
 * Time: O(N)
 * Status: stress-tested
 */
#pragma once

template<class T, class E>
vector<T> reroot(const vector<vector<pair<int, E>>>& g,
                 const vector<T>& val){
  int n = sz(g);
  if(!n) return {};
  vi ord{0}, par(n, -1);
  vector<T> dp = val, res(n);
  rep(i, 0, n){
    int u = ord[i];
    for(auto& [v, e] : g[u]) if(v != par[u])
      par[v] = u, ord.pb(v);
  }
  for(int i = n; i--;){
    int u = ord[i];
    for(auto& [v, e] : g[u]) if(v != par[u])
      dp[v] = dp[v] + e, dp[u] = dp[u] + dp[v];
  }
  for(int u : ord){
    T acc = val[u], suf{};
    for(auto& [v, e] : g[u]) if(v == par[u])
      acc = acc + (res[u] + e);
    for(auto& [v, e] : g[u]) if(v != par[u])
      res[v] = acc, acc = acc + dp[v];
    for(int j = sz(g[u]); j--;){
      int v = g[u][j].first;
      if(v != par[u])
        res[v] = res[v] + suf, suf = dp[v] + suf;
    }
    res[u] = acc;
  }
  return res;
}
