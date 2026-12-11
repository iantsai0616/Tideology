/**
 * Description: Bipartite min vertex cover (size = max matching). cover() lists left u as u,
 *  right v as N+v.
 * Usage: MinimumVertexCover g(N, M); g.addEdge(u, v);
 * Time: O(E sqrt(V))
 * Status: stress-tested
 */
#pragma once

#include "hopcroftKarp.h"

struct MinimumVertexCover : HopcroftKarp{
  using HopcroftKarp::HopcroftKarp;
  vi cover(){
    auto [cnt, mt] = calc();
    vector<bool>left(n, 1), seen(m);
    for(int u : mt) if(u != -1) left[u] = 0;
    vi st, ans;
    rep(i, 0, n) if(left[i]) st.pb(i);
    while(sz(st)){
      int u = st.back();
      st.pop_back();
      left[u] = 1;
      for(int v : g[u]) if(!seen[v] and mt[v] != -1){
        seen[v] = 1;
        st.pb(mt[v]);
      }
    }
    rep(i, 0, n) if(!left[i]) ans.pb(i);
    rep(i, 0, m) if(seen[i]) ans.pb(n + i);
    assert(sz(ans) == cnt);
    return ans;
  }
};
