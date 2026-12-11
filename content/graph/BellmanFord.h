/**
 * Description: Directed, 0-based shortest paths from s, negative weights OK. d[v] = INF if
 *  unreachable, -INF if a negative cycle is on an s-v walk; par = parent.
 * Usage: BellmanFord g(n); g.addEdge(u, v, w);
 *  auto [d, par] = g.calc(s);
 * Time: O(VE)
 * Status: stress-tested
 */
#pragma once

struct BellmanFord{
  struct Edge{ int u, v; ll w; };
  const ll INF = 1LL << 62;
  int n;
  vector<Edge>ed;
  BellmanFord(int N): n(N){}
  void addEdge(int u, int v, ll w){
    ed.pb({u, v, w});
  }
  pair<vector<ll>, vi> calc(int s){
    vector<ll>d(n, INF);
    vi par(n, -1);
    d[s] = 0;
    for(int i = 0, ch = 1; i < n && ch; i++){
      ch = 0;
      for(auto [u, v, w] : ed) if(d[u] != INF){
        ll nd = max(-INF, d[u] + w);
        if(nd < d[v]) d[v] = i == n - 1 ? -INF : nd, par[v] = u, ch = 1;
      }
    }
    for(int i = 0, ch = 1; i < n && ch; i++){
      ch = 0;
      for(auto [u, v, w] : ed)
        if(d[u] == -INF && d[v] != -INF) d[v] = -INF, ch = 1;
    }
    return {d, par};
  }
};
