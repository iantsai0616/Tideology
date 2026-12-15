/**
 * Author: Astra (Milmon's blog)
 * Source: https://qoj.ac/blog/milmon/blog/9836
 * Description: Centroid decomposition, 0-based. go(u, n, calc): u in a tree of n vertices;
 *  calls calc(c, m) for each centroid c of a component of size m, parents first. Inside calc
 *  the component is c plus vertices with fa == -2 reachable from c. fa = centroid tree parent.
 * Usage: Centroid c(n); c.addEdge(u, v); c.go(0, n, calc);
 * Time: O(N \log N) plus the work in calc
 * Status: stress-tested
 */
#pragma once

struct Centroid {
  vector<vi> g; vi fa, sub;
  Centroid(int n) : g(n), fa(n, -2), sub(n){}
  void addEdge(int a, int b){ g[a].pb(b), g[b].pb(a); }
  template<class F>
  int go(int u, int n, F& f, int c = -1, int p = -1){
    int s = 1;
    for(int v : g[u])
      if(v != p && fa[v] == -2) s += go(v, n, f, c, u);
    if(s <= n / 2) return sub[u] = s;
    fa[u] = c, f(u, n);
    for(int v : g[u])
      if(fa[v] == -2) go(v, v == p ? n - s : sub[v], f, u);
    return 0;
  }
}; // 6e7478
