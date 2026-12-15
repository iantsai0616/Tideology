/**
 * Author: Tideology
 * Source: baluteshih cplibrary, Tree/all\_direction\_composition.hpp
 * Description: Rerooting DP. For every root $r$ computes
 * $f(r) = val_r + \sum_{v \sim r} (f_r(v) + e_{rv})$, where $f_r(v)$ is the same value on the
 * subtree of $v$ when $r$ is the root. T needs T() as identity, T+T (associative, commutative)
 * and T+E (pass a subtree value up through an edge). Use the same edge value both ways.
 * Usage: g[u].pb({v, e}), g[v].pb({u, e}); vector<T> ans = reroot(g, val);
 * Time: O(N)
 * Status: stress-tested
 */
#pragma once

template<class T, class E>
vector<T> reroot(vector<vector<pair<int, E>>>& g, vector<T>& val){
  int n = sz(g); if(!n) return {};
  vi ord = {0}, par(n, -1);
  vector<E> pe(n);
  vector<T> dp(n), res(n);
  rep(i, 0, n) for(auto& [v, e] : g[ord[i]]) if(v != par[ord[i]])
    par[v] = ord[i], pe[v] = e, ord.pb(v);
  for(int i = n; i--;){
    int u = ord[i];
    dp[u] = dp[u] + val[u];
    if(i) dp[u] = dp[u] + pe[u], dp[par[u]] = dp[par[u]] + dp[u];
  }
  for(int u : ord){
    T acc = res[u] + val[u], suf = T();
    for(auto& [v, e] : g[u]) if(v != par[u]) res[v] = acc, acc = acc + dp[v];
    for(int j = sz(g[u]); j--;){
      int v = g[u][j].first;
      if(v != par[u]) res[v] = res[v] + suf + pe[v], suf = dp[v] + suf;
    }
    res[u] = acc;
  }
  return res;
}
