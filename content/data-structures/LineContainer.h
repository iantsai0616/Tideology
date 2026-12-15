/**
 * Author: Simon Lindholm
 * Date: 2017-04-20
 * License: CC0
 * Source: own work
 * Description: Max of lines $kx+m$ at integer $x$ (answer fits ll), lines and
 *  queries in any order. Min: add $(-k, -m)$, negate the answer.
 * Usage: LineContainer lc; lc.add(k, m); ll y = lc.query(x);
 * Time: O(\log N) amortized
 * Status: stress-tested
 */
#pragma once

struct CL {
  ll k, m; mutable __int128 p;
  bool operator<(const CL& o) const { return k < o.k; }
  bool operator<(ll x) const { return p < x; }
};
struct LineContainer : multiset<CL, less<>> {
  using I = __int128;
  static constexpr I inf = I(1) << 100;
  I div(I a, I b){ // floored division
    return a / b - ((a ^ b) < 0 && a % b); }
  bool isect(iterator x, iterator y){
    if(y == end()) return x->p = inf, 0;
    if(x->k == y->k) x->p = x->m > y->m ? inf : -inf;
    else x->p = div(I(y->m)-x->m, I(x->k)-y->k);
    return x->p >= y->p;
  }
  void add(ll k, ll m){
    auto z = insert({k, m, 0}), y = z++, x = y;
    while(isect(y, z)) z = erase(z);
    if(x != begin() && isect(--x, y)) isect(x, y = erase(y));
    while((y = x) != begin() && (--x)->p >= y->p)
      isect(x, erase(y));
  }
  ll query(ll x){
    assert(!empty());
    auto l = *lower_bound(x);
    return I(l.k) * x + l.m;
  }
};
