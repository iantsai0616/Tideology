/**
 * Author: Lucian Bicsi
 * Date: 2018-02-14
 * License: CC0
 * Source: Chinese material
 * Description: k-th term (0-indexed) of $S_i = \sum_j S_{i-j-1} tr_j$ given $S_0, \ldots, S_{n-1}$,
 *  modulo global mod (any modulus, mod$^2$ must fit in ll).
 * Usage: linearRec({0, 1}, {1, 1}, k) // k'th Fibonacci number
 * Time: O(n^2 \log k)
 * Status: bruteforce-tested mod 5 for n <= 5
 */
#pragma once

const ll mod = 5; /** exclude-line */

typedef vector<ll> Poly;
ll linearRec(Poly S, Poly tr, ll k){
  int n = sz(tr); if(!n) return 0;

  auto combine = [&](const Poly& a, const Poly& b){
    Poly res(n * 2 + 1);
    rep(i, 0, n+1) rep(j, 0, n+1)
      res[i + j] = (res[i + j] + a[i] * b[j]) % mod;
    for(int i = 2 * n; i > n; --i) rep(j, 0, n)
      res[i - 1 - j] = (res[i - 1 - j] + res[i] * tr[j]) % mod;
    res.resize(n + 1);
    return res;
  };

  Poly pol(n + 1), e(pol);
  pol[0] = e[1] = 1;

  for(auto t = k + 1ULL; t; t /= 2){
    if(t % 2) pol = combine(pol, e);
    if(t > 1) e = combine(e, e);
  }

  ll res = 0;
  rep(i, 0, n) res = (res + pol[i + 1] * S[i]) % mod;
  return res;
}
