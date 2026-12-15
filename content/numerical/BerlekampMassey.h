/**
 * Author: Lucian Bicsi
 * Date: 2017-10-31
 * License: CC0
 * Source: Wikipedia
 * Description: Shortest c with $s_i = \sum_j c_j s_{i-j-1}$, prime mod, $mod^2$ fits ll. Use ModPow.h or NTT Pow with normalized base.
 *  $2n$ terms suffice for order $n$. Feed c to linearRec as tr.
 * Usage: berlekampMassey({0, 1, 1, 3, 5, 11}) // {1, 2}
 * Time: O(N^2)
 * Status: bruteforce-tested mod 5 for n <= 5 and all s
 */
#pragma once

#include "../number-theory/ModPow.h"

vector<ll> berlekampMassey(vector<ll> s){
  int n = sz(s), L = 0, m = 0;
  vector<ll> C(n + 1), B(n + 1), T;
  C[0] = B[0] = 1;

  ll b = 1;
  rep(i, 0, n){ ++m;
    ll d = s[i] % mod;
    rep(j, 1, L+1) d = (d + C[j] * s[i - j]) % mod;
    if(!d) continue;
    T = C; ll coef = d * modpow(b, mod-2) % mod;
    rep(j, m, n) C[j] = (C[j] - coef * B[j - m]) % mod;
    if(2 * L > i) continue;
    L = i + 1 - L; B = T; b = d; m = 0;
  }

  C.resize(L + 1); C.erase(C.begin());
  for(ll& x : C) x = (mod - x) % mod;
  return C;
}
