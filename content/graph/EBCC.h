/**
 * Description: Bridges and 2-edge-connected components, undirected multigraph.
 *  build() returns count; id[v]: component; is\_bridge[i]: i-th added edge.
 * Usage: EBCC g(n); g.add_edge(u, v); int k = g.build();
 * Time: O(V+E)
 * Status: stress-tested, including parallel edges
 */
#pragma once

struct EBCC{
  int n, m = 0, nbcc = 0, ti = 0;
  vector<vector<pii>>g;
  vi in, low, id, is_bridge;
  EBCC(int n_): n(n_), g(n_){}
  void add_edge(int u, int v){
    g[u].pb({v, m});
    g[v].pb({u, m++});
  } // ba55d2
  int build(){
    nbcc = ti = 0; in.assign(n, -1); id.assign(n, -1);
    low.resize(n); is_bridge.assign(m, 0);
    vi it(n), pe(n, -1), stk, path;
    rep(s, 0, n) if(in[s] == -1){
      in[s] = low[s] = ti++; stk.pb(s); path.pb(s);
      while(sz(stk)){
        int u = stk.back();
        if(it[u] < sz(g[u])){
          auto [v, e] = g[u][it[u]++];
          if(e == pe[u]) continue;
          if(in[v] != -1) low[u] = min(low[u], in[v]);
          else pe[v] = e, path.pb(v),
            in[v] = low[v] = ti++, stk.pb(v);
        }else{
          stk.pop_back();
          if(low[u] == in[u]){
            int v;
            do v=path.back(), path.pop_back(), id[v]=nbcc;
            while(v != u);
            nbcc++;
          }
          if(pe[u] != -1){
            int p = stk.back();
            low[p] = min(low[p], low[u]);
            if(low[u] > in[p]) is_bridge[pe[u]] = 1;
          }
        }
      }
    } // 87fe89
    return nbcc;
  }
}; // 13fc0a
