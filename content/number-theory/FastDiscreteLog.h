/**
 * Author: Tideology
 * Date: 2026-12-11
 * License: CC0
 * Source: https://oi-wiki.org/math/number-theory/discrete-logarithm/
 * Description: Many discrete logs for a fixed prime $p < 2^{31}$ and primitive root $g$
 * (PrimitiveRoot.h; a non-root hangs). query(y) gives the $x \in [0, p-1)$ with $g^x \equiv y$, $0 < y < p$.
 * Logs of $1..L$, $L = \lfloor\sqrt p\rfloor + 1$, come from a sieve ($\log ab = \log a + \log b$)
 * plus one shared BSGS table for the $\pi(L)$ primes, block $B = \sqrt{\pi(L) p}$.
 * For $y > L$ let $p = vy + r$: $\log y = \log(-1) + \log r - \log v = \log(y - r) - \log(v + 1)$,
 * recurse on $\min(r, y - r) \le y/2$.
 * Time: $O(p^{3/4} / \sqrt{\log p})$ init, $O(\log p)$ per query
 * Status: stress-tested, Library Checker discrete\_logarithm\_fixed\_mod
 */
#pragma once

struct FastDLog {
  ll p, m, L; vector<ll> lg;
  FastDLog(ll p_, ll g) : p(p_), m(p_ - 1), L((ll)sqrt(p_) + 1), lg(L + 1) {
    ll n = min(L, m), B, K = 1, s = 1, gi = 1; vector<ll> f(n + 1), pr;
    for(ll i = 2; i <= n; i++){
      if(!f[i]) f[i] = i, pr.pb(i);
      for(ll q : pr){ if(q > f[i] || i * q > n) break; f[i * q] = q; }
    }
    B = min(m, (ll)sqrt((double)sz(pr) * (double)p) + 1);
    while(K < 2 * B) K *= 2;
    vector<int> key(K), val(K); // open addressing, key 0 = empty
    for(ll j = 0; j < B; j++, s = s * g % p){
      ll h = s & (K - 1);
      while(key[h]) h = (h + 1) & (K - 1);
      key[h] = (int)s, val[h] = (int)j;
    }
    for(ll e = m - B; e; e /= 2, g = g * g % p) if(e & 1) gi = gi * g % p;
    for(ll i = 2; i <= n; i++){
      if(f[i] < i){ lg[i] = (lg[f[i]] + lg[i / f[i]]) % m; continue; }
      for(ll k = 0, c = i;; k += B, c = c * gi % p){
        ll h = c & (K - 1);
        while(key[h] && key[h] != c) h = (h + 1) & (K - 1);
        if(key[h]){ lg[i] = k + val[h]; break; }
      }
    }
  }
  ll query(ll y){
    ll r = 0;
    while(y > L){
      ll v = p / y, w = p % y;
      if(w < y - w) r += m / 2 - lg[v], y = w;
      else r -= lg[v + 1], y -= w;
    }
    return ((r + lg[y]) % m + m) % m;
  }
};
