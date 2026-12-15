/**
 * Author: Benjamin Qi, Oleksandr Kulkov, chilli
 * Date: 2020-01-12
 * License: CC0
 * Source: https://codeforces.com/blog/entry/53170, https://github.com/bqi343/USACO/blob/master/Implementations/content/graphs%20(12)/Trees%20(10)/HLD%20(10.3).h
 * Description: Heavy-light decomposition, root 0, adj = undirected adjacency list (no recursion).
 *  Path/subtree add and max query; VALS\_EDGES: edge (v, par[v]) is stored at v.
 *  process(u, v, op) calls op(l, r) on unordered [l, r) segments and returns LCA.
 *  Supply Node(0,N), add(l,r,x), query(l,r) = max, and const inf.
 * Usage: HLD<false> h(adj); h.tree->set(0, n, 0); // init 0
 *  modifyPath(u, v, x); queryPath(u, v); querySubtree(v);
 * Time: O((\log N)^2)
 * Status: stress-tested against old HLD
 */
#pragma once

#include "../data-structures/LazySegmentTree.h"

template <bool VALS_EDGES> struct HLD {
  int N, tim = 0;
  vector<vi> adj;
  vi par, siz, rt, pos;
  Node *tree;
  HLD(vector<vi> adj_)
    : N(sz(adj_)), adj(move(adj_)), par(N, -1), siz(N, 1),
      rt(N), pos(N), tree(new Node(0, N)){
    vi q{0}; // BFS order, no recursion
    rep(i, 0, N) for(int u : adj[q[i]]){
      par[u] = q[i]; q.pb(u);
      adj[u].erase(find(all(adj[u]), q[i]));
    }
    for(int i = N; --i > 0;) siz[par[q[i]]] += siz[q[i]];
    for(auto &a : adj) for(int &v : a)
      if(siz[v] > siz[a[0]]) swap(v, a[0]);
    for(vi st{0}; sz(st);){
      int v = st.back(); st.pop_back(); pos[v] = tim++;
      for(int i = sz(adj[v]); i--; st.pb(adj[v][i]))
        rt[adj[v][i]] = i ? adj[v][i] : rt[v];
    }
  } // 698e41
  template <class B> int process(int u, int v, B op){
    for(;; v = par[rt[v]]){
      if(pos[u] > pos[v]) swap(u, v);
      if(rt[u] == rt[v]) break;
      op(pos[rt[v]], pos[v] + 1);
    }
    op(pos[u] + VALS_EDGES, pos[v] + 1); return u;
  }
  int lca(int u, int v){
    return process(u, v, [](int, int){});
  }
  void modifyPath(int u, int v, ll val){
    process(u, v, [&](int l, int r){ tree->add(l, r, val); });
  } // 2cb274
  ll queryPath(int u, int v){ // Modify depending on problem
    ll res = -inf;
    process(u, v, [&](int l, int r){
        res = max(res, tree->query(l, r));
    });
    return res;
  }
  ll querySubtree(int v){ // modifySubtree is similar
    return tree->query(pos[v] + VALS_EDGES, pos[v] + siz[v]);
  }
}; // a42dcc
