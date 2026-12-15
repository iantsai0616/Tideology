/**
 * Author: Astra (Milmon's blog)
 * Source: https://qoj.ac/blog/milmon/blog/9836
 * Description: Block-cut (round-square) tree of an undirected graph, 0-based. After build(),
 *  nodes $\ge n$ are biconnected blocks; t[x] = children of x, every block's children are
 *  its vertices except its parent; sz(t) nodes. Isolated vertices get no block. v < n is a
 *  cut vertex iff its degree in the tree (children + parent) is >= 2.
 * Usage: BlockCut b(n); b.addEdge(u, v); b.build(); // b.t
 * Time: O(V + E)
 * Status: stress-tested
 */
#pragma once

struct BlockCut {
  int n, top = 0; vi pos, st; vector<vi> g, t;
  BlockCut(int n) : n(n), pos(n), st(n + 1), g(n), t(n){}
  void addEdge(int a, int b){ g[a].pb(b), g[b].pb(a); }
  int dfs(int u, int p = -1){
    if(pos[u]) return pos[u];
    int low = pos[u] = ++top; st[top] = u;
    for(int v : g[u]) low = min(low, dfs(v, u));
    if(p >= 0 && low == pos[p]){
      t[p].pb(sz(t)), t.pb({});
      while(top >= pos[u]) t.back().pb(st[top--]);
    }
    return low;
  }
  void build(){ rep(i, 0, n) if(!pos[i]) dfs(i); }
}; // 377366
