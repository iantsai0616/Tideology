/**
 * Author: Simon Lindholm
 * Description: mo(Q, add, del, calc): Q[i] = [l, r), 0-indexed; add/del(i, e) insert
 *  or remove index i at the left (e = 0) or right (e = 1) end; returns calc() per query,
 *  in input order. On a tree: Euler tour st[v], en[v] (2n slots); add/del toggle the vertex
 *  (on the path iff seen once). Path u--v, st[u] $\le$ st[v]: inclusive window [st[u], st[v]] if
 *  u is an ancestor of v, else [en[u], st[v]] plus lca(u, v) separately.
 * Usage: auto ans = mo(Q, add, del, [\&]{ return cur; });
 * Time: O(N \sqrt Q) moves
 * Status: stress-tested
 */
#pragma once

template<class Add, class Del, class Calc>
auto mo(vector<pii> Q, Add add, Del del, Calc calc, int blk=0){
  if(!blk){ int R = 1; for(auto [l, r] : Q) R = max(R, r);
    blk = max<int>(1, R / sqrt(sz(Q) + 1)); }
  using T=decltype(calc()); vector<T> ans(sz(Q));
  int L=0, R=0; vi ord(sz(Q)); iota(all(ord), 0);
  sort(all(ord), [&](int i, int j){
    auto [a, b]=Q[i]; auto [c, d]=Q[j];
    return pii(a/blk, b^-(a/blk&1)) < pii(c/blk, d^-(c/blk&1));
  });
  for(int i:ord){
    auto [l, r]=Q[i];
    while(L>l) add(--L, 0);
    while(R<r) add(R++, 1);
    while(L<l) del(L++, 0);
    while(R>r) del(--R, 1);
    ans[i]=calc();
  }
  return ans;
} // 8ed30a
