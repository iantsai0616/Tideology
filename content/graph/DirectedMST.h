/**
 * Author: chilli, Takanori MAEHARA, Benq, Simon Lindholm
 * Date: 2019-05-10
 * License: CC0
 * Source: https://github.com/spaghetti-source/algorithm/blob/master/graph/arborescence.cc
 * and https://github.com/bqi343/USACO/blob/42d177dfb9d6ce350389583cfa71484eb8ae614c/Implementations/content/graphs%20(12)/Advanced/DirectedMST.h for the reconstruction
 * Description: Min-cost arborescence rooted at r; edge \{a, b, w\} is $a \to b$. Returns
 *  \{cost, par\} (par[r] = -1), \{-1, \{\}\} if none. Needs RollbackUF (not printed):
 *  find (no path compression), join, time(), rollback(t).
 * Usage: auto [cost, par] = dmst(n, r, g); // vector<Edge> g
 * Time: O(E \log V)
 * Status: Stress-tested, also tested on NWERC 2018 fastestspeedrun
 */
#pragma once

#include "../data-structures/UnionFindRollback.h"

struct Edge { int a, b; ll w; };
struct Hp { /// lazy skew heap node
  Edge key;
  Hp *l, *r;
  ll delta;
  void prop(){
    key.w += delta;
    if(l) l->delta += delta;
    if(r) r->delta += delta;
    delta = 0;
  }
  Edge top(){ prop(); return key; }
};
Hp *merge(Hp *a, Hp *b){
  if(!a || !b) return a ?: b;
  a->prop(), b->prop();
  if(a->key.w > b->key.w) swap(a, b);
  swap(a->l, (a->r = merge(b, a->r)));
  return a;
} // cc0a8e
void pop(Hp*& a){ a->prop(); a = merge(a->l, a->r); }

pair<ll, vi> dmst(int n, int r, vector<Edge>& g){
  RollbackUF uf(n);
  vector<Hp*> heap(n); vector<Hp> pool(sz(g));
  rep(i, 0, sz(g)) heap[g[i].b] =
    merge(heap[g[i].b], &(pool[i] = {g[i], 0, 0, 0}));
  ll res = 0;
  vi seen(n, -1), path(n), par(n);
  seen[r] = r;
  vector<Edge> Q(n), in(n, {-1, -1, 0});
  deque<tuple<int, int, vector<Edge>>> cycs; // 91af38
  rep(s, 0, n){
    int u = s, qi = 0, w;
    while(seen[u] < 0){
      if(!heap[u]) return {-1, {}};
      Edge e = heap[u]->top();
      heap[u]->delta -= e.w, pop(heap[u]);
      Q[qi] = e, path[qi++] = u, seen[u] = s;
      res += e.w, u = uf.find(e.a);
      if(seen[u] == s){ /// found cycle, contract
        Hp* cyc = 0;
        int end = qi, time = uf.time();
        do cyc = merge(cyc, heap[w = path[--qi]]);
        while(uf.join(u, w));
        u = uf.find(u), heap[u] = cyc, seen[u] = -1;
        cycs.push_front({u, time, {&Q[qi], &Q[end]}});
      }
    }
    rep(i, 0, qi) in[uf.find(Q[i].b)] = Q[i];
  } // 6425a8

  for(auto& [u, t, comp] : cycs){ // restore sol (optional)
    uf.rollback(t);
    Edge inEdge = in[u];
    for(auto& e : comp) in[uf.find(e.b)] = e;
    in[uf.find(inEdge.b)] = inEdge;
  }
  rep(i, 0, n) par[i] = in[i].a;
  return {res, par};
} // 5b3437
