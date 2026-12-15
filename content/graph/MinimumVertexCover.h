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
    calc(); vi ans; // d[u] marks reachable left vertices
    rep(u, 0, n) if(!d[u]) ans.pb(u);
    rep(v, 0, m) if(r[v] != -1 && d[r[v]]) ans.pb(n + v);
    return ans;
  }
};
