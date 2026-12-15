/**
 * Author: chilli, Takanori MAEHARA, Benq, Simon Lindholm; Astra (reconstruction)
 * Date: 2019-05-10
 * License: CC0
 * Source: https://github.com/spaghetti-source/algorithm/blob/master/graph/arborescence.cc,
 *  https://qoj.ac/blog/milmon/blog/9836
 * Description: Min-cost arborescence rooted at r; edge \{a, b, w\} is $a \to b$. Returns
 *  \{cost, par\} (par[r] = -1), \{-1, \{\}\} if none. Cycles become new nodes n, n+1, ...
 *  (fa = contraction tree), in[x] = chosen edge into x, fixed top-down at the end.
 * Usage: auto [cost, par] = dmst(n, r, g); // vector<Edge> g
 * Time: O(E \log V)
 * Status: stress-tested
 */
#pragma once

struct Edge { int a, b; ll w; };
struct Hp { /// lazy skew heap node
  Edge key; Hp *l, *r; ll delta; int id;
  void prop(){
    key.w += delta;
    if(l) l->delta += delta;
    if(r) r->delta += delta;
    delta = 0;
  }
}; // 63a11a
Hp* merge(Hp* a, Hp* b){
  if(!a || !b) return a ?: b;
  a->prop(), b->prop();
  if(a->key.w > b->key.w) swap(a, b);
  swap(a->l, (a->r = merge(b, a->r)));
  return a;
} // ce009a
void pop(Hp*& a){ a->prop(); a = merge(a->l, a->r); }
pair<ll, vi> dmst(int n, int r, vector<Edge>& g){
  int k = n; ll res = 0;
  vi uf(2 * n), fa(2 * n, -1), seen(2 * n, -1), in(2 * n, -1);
  iota(all(uf), 0);
  auto find = [&](int x){
    while(uf[x] != x) x = uf[x] = uf[uf[x]];
    return x; };
  vector<Hp*> h(2 * n); vector<Hp> pool(sz(g));
  rep(i, 0, sz(g)) pool[i] = {g[i], 0, 0, 0, i},
    h[g[i].b] = merge(h[g[i].b], &pool[i]);
  seen[r] = n;
  rep(s, 0, n) for(int u = find(s); seen[u] < 0;){
    seen[u] = s;
    while(h[u] && find(h[u]->key.a) == u) pop(h[u]); // loop
    if(!h[u]) return {-1, {}};
    Hp* e = h[u]; e->prop(), in[u] = e->id, res += e->key.w;
    e->delta -= e->key.w, pop(h[u]);
    int v = find(e->key.a);
    if(seen[v] != s){ u = v; continue; }
    Hp* c = 0; /// found cycle, contract into k
    for(int x = u; x != k;){
      int y = find(g[in[x]].a);
      fa[x] = uf[x] = k, c = merge(c, h[x]), x = find(y);
    }
    h[k] = c, u = k++;
  }
  vi par(n, -1);
  for(int i = k; i--;) if(in[i] >= 0){
    auto e = g[in[i]]; par[e.b] = e.a;
    // This edge replaces all choices below i on its path.
    for(int v = e.b; v != i; v = fa[v]) in[v] = -1;
  }
  return {res, par};
} // 387d44
