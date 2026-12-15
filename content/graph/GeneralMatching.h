/**
 * Author: Astra (Milmon's blog)
 * Source: https://qoj.ac/blog/milmon/blog/9836
 * Description: Max matching in a general undirected graph, 0-based. calc() returns \{size, mt\},
 *  mt[v] = partner or -1. Internally 1-based, 0 = unmatched.
 * Usage: GeneralMatching g(n); g.addEdge(u, v); g.calc();
 * Time: O(N^3)
 * Status: stress-tested
 */
#pragma once

struct GeneralMatching {
  int n; vector<vi> g; vi m, l, r;
  GeneralMatching(int n): n(n), g(n+1), m(n+1), l(n+1), r(n+1){}
  void addEdge(int a, int b){ g[++a].pb(++b), g[b].pb(a); }
  void flip(int x, int y){
    int z = exchange(m[x], y);
    if(m[z] == x) flip(l[x], r[x]), flip(r[x], l[x]);
  }
  bool aug(int s){
    vi b(n + 1), q{0, s}; b[s] = 1;
    rep(i, 1, sz(q)){ int x = q[i];
      for(int y : g[x]) while(b[y] ? b[x] != b[y] : !b[m[y]]){
        int k = b[y] ? max(b[x], b[y]) : 0, u = k ? q[k] : y;
        int z = m[u];
        if(!z) return flip(x, y), m[y] = x, 1;
        l[z] = x, r[z] = y, b[z] = k ? k : sz(q), q.pb(z);
        if(k) replace(all(b), k, b[l[u]]);
      }
    }
    return 0;
  }
  pair<int, vi> calc(){
    fill(all(m), 0); int c = 0; vi mt(n);
    rep(i, 1, n + 1) if(!m[i]) c += aug(i);
    rep(i, 0, n) mt[i] = m[i + 1] - 1;
    return {c, mt};
  }
}; // 8c71e6
