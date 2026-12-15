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
  ll k, m; mutable ll p;
  bool operator<(const CL& o) const { return k < o.k; }
  bool operator<(ll x) const { return p < x; }
};
struct LineContainer : multiset<CL, less<>> {
  using I = __int128;
  I edge; // max at LLONG_MIN, also used as -inf in p
  // Doubles: double k,m,p,x; use +/-INFINITY and a/b,
  // drop edge, casts and clamp.
  I div(I a, I b){ // floored division
    return a / b - ((a ^ b) < 0 && a % b); }
  bool isect(iterator x, iterator y){
    if(y == end()) return x->p = LLONG_MAX, 0;
    if(x->k == y->k) x->p = x->m > y->m ? LLONG_MAX : LLONG_MIN;
    else x->p = clamp<I>(div(I(y->m)-x->m, I(x->k)-y->k),
                         LLONG_MIN, LLONG_MAX);
    return x->p >= y->p;
  }
  void add(ll k, ll m){
    I v = I(k)*LLONG_MIN + m;
    edge = empty() ? v : max(edge, v);
    auto z = insert({k, m, 0}), y = z++, x = y;
    while(isect(y, z)) z = erase(z);
    if(x != begin() && isect(--x, y)) isect(x, y = erase(y));
    while((y = x) != begin() && (--x)->p >= y->p)
      isect(x, erase(y));
  }
  ll query(ll x){
    assert(!empty());
    if(x == LLONG_MIN) return edge;
    auto l = *lower_bound(x);
    return I(l.k) * x + l.m;
  }
};
