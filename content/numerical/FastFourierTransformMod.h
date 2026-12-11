/**
 * Description: convMod(a, b, M) = $a \cdot b$ mod any M (runtime value) via NTT mod 3 primes + CRT.
 *  Entries in $[0, M)$, $M \le 2^{31}$, $|a|+|b|-1 \le$ N. Uses NTT<P, root> from NumberTheoreticTransform.h.
 * Usage: vl c = convMod(a, b, 1000000007); // size |a|+|b|-1
 * Time: O(N \log N)
 * Status: stress-tested, Library Checker
 */
#pragma once

#include "NumberTheoreticTransform.h"

typedef vector<ll> vl;
template<ll P, ll R> vl convP(NTT<P, R>& f, const vl& a, const vl& b, int n){
  vl x(n), y(n);
  rep(i, 0, sz(a)) x[i] = a[i] % P;
  rep(i, 0, sz(b)) y[i] = b[i] % P;
  f(x), f(y);
  rep(i, 0, n) x[i] = x[i] * y[i] % P;
  f(x, true);
  return x;
} // b3b378
vl convMod(const vl& a, const vl& b, ll M){
  if(a.empty() || b.empty()) return {};
  const ll p0 = mod, p1 = 1004535809, p2 = 469762049; // all with root 3
  static NTT<p1, 3> f1; static NTT<p2, 3> f2;
  int s = sz(a) + sz(b) - 1, n = 1;
  while(n < s) n <<= 1;
  vl x = convP(ntt, a, b, n), y = convP(f1, a, b, n), z = convP(f2, a, b, n);
  ll i01 = f1.pw(p0, p1 - 2), p01 = p0 * p1, i012 = f2.pw(p01 % p2, p2 - 2);
  vl ret(s);
  rep(i, 0, s){
    ll b1 = (y[i] - x[i] + p1) % p1 * i01 % p1;
    ll b2 = (z[i] - (x[i] + p0 * b1) % p2 + p2) % p2 * i012 % p2;
    ret[i] = (ll)((x[i] + (__int128)p0 * b1 + (__int128)p01 * b2) % M);
  }
  return ret;
} // 1f21fc
