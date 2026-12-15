/**
 * Author: Astra (Milmon's blog)
 * Source: https://qoj.ac/blog/milmon/blog/9836
 * Description: Dominator tree of a directed graph from s, 0-based: after build(s), dom[v] =
 *  immediate dominator, dom[s] = s, -1 if unreachable. Build once.
 * Usage: DominatorTree d(n); d.add_edge(u, v); d.build(s);
 * Time: O((V+E) \log V)
 * Status: stress-tested against the definition
 */
#pragma once

struct DominatorTree {
  int n, t = 0; vector<vi> g, r, b;
  vi a{0}, d, p, s, w, id, dom;
  DominatorTree(int n) : n(n), g(n+1), r(n+1), b(n+1), dom(n){
    d = p = s = w = id = vi(n + 1); }
  void add_edge(int u, int v){ g[u + 1].pb(v + 1); }
  int get(int x, int u = 0){
    int &y = p[x], &z = w[x];
    if(!d[x]){
      d[x] = s[x] = ++t, z = x, y = u, a.pb(x);
      for(int v : g[x]) r[v].pb(x), get(v, x);
    } else if(d[y] > t){
      int v = get(y);
      if(s[v] < s[z]) z = v;
      y = p[y];
    }
    return z;
  }
  void build(int root){
    for(get(root + 1); t; --t){
      int x = a[t];
      for(int y : r[x]) s[x] = min(s[x], s[get(y)]);
      for(int y : b[t]) id[y] = get(y);
      b[s[x]].pb(x);
    }
    for(int x : a) id[x] = id[x] == x ? a[s[x]] : id[id[x]];
    rep(v, 0, n) dom[v] = id[v + 1] - 1;
    dom[root] = root;
  }
}; // 7f62eb
