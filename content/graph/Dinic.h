/**
 * Author: chilli
 * Date: 2019-04-26
 * License: CC0
 * Source: https://cp-algorithms.com/graph/dinic.html
 * Description: Max flow. addEdge(a, b, c, rc = 0), rc = reverse cap. leftOfMinCut(v):
 *  v on s side; e.flow(): flow on e. Use hopcroftKarp for matching.
 * Usage: Dinic g(n); g.addEdge(u, v, c); ll f = g.calc(s, t);
 * Time: O(VE\log U), U = max cap; O(E\sqrt V) for matching
 * Status: Tested on SPOJ FASTFLOW and SPOJ MATCHING, stress-tested
 */
#pragma once

struct Dinic{
  struct Edge{
    int to, rev;
    ll c, oc;
    ll flow(){ return max(oc - c, 0LL); } // if you need flows
  };
  vi lvl, ptr, q;
  vector<vector<Edge>>adj;
  Dinic(int n) : lvl(n), ptr(n), q(n), adj(n){}
  void addEdge(int a, int b, ll c, ll rcap = 0){
    adj[a].push_back({b, sz(adj[b]), c, c});
    adj[b].push_back({a, sz(adj[a]) - 1, rcap, rcap});
  } // a45d7e
  ll dfs(int v, int t, ll f){
    if(v == t || !f) return f;
    for(int &i = ptr[v]; i < sz(adj[v]); i++){
      Edge &e = adj[v][i];
      if(lvl[e.to] == lvl[v] - 1)
        if(ll p = dfs(e.to, t, min(f, e.c))){
          e.c -= p, adj[e.to][e.rev].c += p;
          return p;
        }
    }
    return 0;
  } // 7d8be8
  ll calc(int s, int t){
    ll flow = 0; q[0] = t; // BFS from t: no dead ends in dfs
    rep(L, 0, 31) do { // 'int L=30' maybe faster for random data
      lvl = ptr = vi(sz(q));
      int qi = 0, qe = lvl[t] = 1;
      while(qi < qe and !lvl[s]){
        int v = q[qi++];
        for(Edge &e : adj[v])
          if(!lvl[e.to] and adj[e.to][e.rev].c >> (30 - L))
            q[qe++] = e.to, lvl[e.to] = lvl[v] + 1;
      }
      while(ll p = dfs(s, t, LLONG_MAX)) flow += p;
    }while(lvl[s]);
    return flow;
  }
  bool leftOfMinCut(int a){ return lvl[a] == 0; }
}; // fa9f49
