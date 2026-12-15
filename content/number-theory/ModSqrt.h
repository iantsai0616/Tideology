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

ll sqrt(ll a, ll p){
  a %= p; if(a < 0) a += p;
  if(!a || p == 2) return a;
  auto pw = [&](ll x, ll e){
    ll r = 1;
    for(; e; e >>= 1, x = x*x%p) if(e&1) r = r*x%p;
    return r;
  };
  assert(pw(a, (p-1)/2) == 1); // else no solution
  if(p % 4 == 3) return pw(a, (p+1)/4);
  ll s = p - 1, n = 2;
  int r = 0, m;
  while(s % 2 == 0)
    ++r, s /= 2;
  /// find a non-square mod p
  while(pw(n, (p - 1) / 2) != p - 1) ++n;
  ll x = pw(a, (s + 1) / 2);
  ll b = pw(a, s), g = pw(n, s);
  for(;; r = m){
    ll t = b;
    for(m = 0; m < r && t != 1; ++m)
      t = t * t % p;
    if(m == 0) return x;
    ll gs = pw(g, 1LL << (r - m - 1));
    g = gs * gs % p;
    x = x * gs % p;
    b = b * g % p;
  }
}
