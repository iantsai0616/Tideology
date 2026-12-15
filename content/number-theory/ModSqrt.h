/**
 * Author: Simon Lindholm
 * Date: 2016-08-31
 * License: CC0
 * Source: http://eli.thegreenplace.net/2009/03/07/computing-modular-square-roots-in-python/
 * Description: sqrt(a, p): x with $x^2 \equiv a \pmod p$ ($p - x$ is the other), prime $p<2^{31}$;
 *  asserts if $a^{(p-1)/2} \equiv -1$ for odd p.
 * Time: O(\log^2 p) worst case, O(\log p) for most $p$
 * Status: Tested for all a, p <= 10000
 */
#pragma once

#include "ModMulLL.h"

ll sqrt(ll a, ll p){
  a %= p; if(a < 0) a += p;
  if(a == 0) return 0;
  assert(modpow(a, (p-1)/2, p) == 1); // else no solution
  if(p % 4 == 3) return modpow(a, (p+1)/4, p);
  ll s = p - 1, n = 2;
  int r = 0, m;
  while(s % 2 == 0)
    ++r, s /= 2;
  /// find a non-square mod p
  while(modpow(n, (p - 1) / 2, p) != p - 1) ++n;
  ll x = modpow(a, (s + 1) / 2, p);
  ll b = modpow(a, s, p), g = modpow(n, s, p);
  for(;; r = m){
    ll t = b;
    for(m = 0; m < r && t != 1; ++m)
      t = t * t % p;
    if(m == 0) return x;
    ll gs = modpow(g, 1LL << (r - m - 1), p);
    g = gs * gs % p;
    x = x * gs % p;
    b = b * g % p;
  }
}
