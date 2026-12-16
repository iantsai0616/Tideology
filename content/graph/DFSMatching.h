/**
 * Description: Same as HopcroftKarp but simpler; no l array.
 * Usage: DFSMatching g(N, M); g.addEdge(u, v); g.calc();
 * Time: O(VE)
 * Status: stress-tested
 */
#pragma once

struct DFSMatching{
  int n, m, src;
  vector<vi>g;
  vi r, vis;
  DFSMatching(int N, int M): n(N), m(M), g(N){}
  void addEdge(int u, int v){ g[u].pb(v); }
  bool dfs(int u){
    if(vis[u] == src) return 0;
    vis[u] = src;
    for(int v : g[u])
      if(r[v] == -1 or dfs(r[v])) return r[v] = u, 1;
    return 0;
  }
  pair<int, vi> calc(){
    int ans = 0;
    r.assign(m, -1);
    vis.assign(n, -1);
    for(src = 0; src < n; src++) ans += dfs(src);
    return {ans, r};
  }
};
