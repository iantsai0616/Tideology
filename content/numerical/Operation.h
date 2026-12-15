/**
 * Author: David Rydh, Per Austrin
 * Date: 2003-03-16
 * Description: Mod 998244353 (NumberTheoreticTransform.h); coefficients low to high in [0, mod).
 *  Mul(a, b, k) = first k terms of $ab$. kthTerm(a, c, k) = $a_k$, $a_i = \sum_{j=1}^{d} c_j a_{i-j}$ given
 *  $a_0..a_{d-1}$, $O(d \log d \log k)$. Inverse ($a_0 \ne 0$), Ln ($a_0 = 1$), Exp ($a_0 = 0$),
 *  Sqrt (\{-1\} if none), PolyPow(a, k) (ll $k \ge 0$, may be huge) return the result mod $x^{|a|}$.
 *  Divide(a, b) = \{Q, R\} with $a = bQ + R$, b.back() $\ne 0$. Evaluate(a, x) = \{$a(x_i)$\}.
 *  Interpolate(x, y) passes through $(x_i, y_i)$, x distinct. TaylorShift(a, c) = $a(x + c)$.
 *  Sqrt needs sqrt from ModSqrt.h.
 *  Mul needs $|a|+|b|-1 \le N$, otherwise lengths $\le N/2$ ($d < N/2$ for kthTerm).
 * Time: O(n \log n); Evaluate, Interpolate O(n \log^2 n)
 */
#pragma once

#include "NumberTheoreticTransform.h"
#include "../number-theory/ModSqrt.h"

typedef vector<ll> Poly;
Poly Mul(Poly a, Poly b, int bound = N) {
  if(a.empty() || b.empty()) return {};
  int m = sz(a) + sz(b) - 1, n = 1;
  if(min(sz(a), sz(b)) <= 32){
    Poly c(min(m, bound));
    rep(i, 0, sz(a)) rep(j, 0, min(sz(b), sz(c)-i))
      c[i+j] = add(c[i+j], mul(a[i], b[j]));
    return c;
  }
  while (n < m) n <<= 1;
  a.resize(n), b.resize(n);
  ntt(a), ntt(b);
  rep(i, 0, n) a[i] = mul(a[i], b[i]);
  ntt(a, true), a.resize(min(m, bound));
  return a;
} // 046f37
ll kthTerm(Poly a, Poly c, ll k) { // Bostan-Mori
  int d = sz(c);
  Poly Q(d + 1), P; Q[0] = 1;
  rep(i, 0, d) Q[i + 1] = (mod - c[i]) % mod;
  for (P = Mul(a, Q, d); k; k >>= 1) {
    Poly R = Q; // Q(-x)
    for (int i = 1; i < sz(R); i += 2) R[i] = (mod - R[i]) % mod;
    Poly U = Mul(P, R), V = Mul(Q, R);
    P.clear(), Q.clear();
    for (int i = (int)(k & 1); i < sz(U); i += 2) P.pb(U[i]);
    for (int i = 0; i < sz(V); i += 2) Q.pb(V[i]);
  }
  return P.empty() ? 0 : P[0];
} // 99a87f
Poly Inverse(Poly a) {
  // O(NlogN), a[0] != 0
  int n = sz(a);
  Poly res(1, Pow(a[0], mod - 2));
  for (int m = 1; m < n; m <<= 1) {
    if (n < m * 2) a.resize(m * 2);
    Poly v1(a.begin(), a.begin() + m * 2), v2 = res;
    v1.resize(m * 4), v2.resize(m * 4);
    ntt(v1), ntt(v2);
    rep(i, 0, m * 4)
      v1[i] = mul(mul(v1[i], v2[i]), v2[i]);
    ntt(v1, true);
    res.resize(m * 2);
    rep(i, 0, m)
      res[i] = add(res[i], res[i]);
    rep(i, 0, m * 2)
      res[i] = sub(res[i], v1[i]);
  }
  res.resize(n);
  return res;
} // d0cdd2
pair <Poly, Poly> Divide(Poly a, Poly b) {
  // a = bQ + R, O(NlogN), b.back() != 0
  int n = sz(a), m = sz(b), k = n - m + 1;
  if (n < m) return {{0}, a};
  Poly ra(a.rbegin(), a.rend()), rb = b; ra.resize(k);
  reverse(all(rb)), rb.resize(k);
  Poly Q = Mul(ra, Inverse(rb), k);
  reverse(all(Q));
  Poly res = Mul(b, Q), R(m - 1);
  rep(i, 0, m - 1)
    R[i] = sub(a[i], res[i]);
  return {Q, R};
} // 761864
Poly Sqrt(Poly a) {
  int n = sz(a), t = 0;
  while(t < n && !a[t]) t++;
  if(t == n) return a;
  if(t & 1) return {-1};
  if(Pow(a[t], (mod-1)/2) != 1) return {-1};
  Poly q{sqrt(a[t], mod)};
  for(int m = 1; m < n-t; m *= 2){
    int k = min(2*m, n-t);
    q.resize(k);
    Poly b(a.begin()+t, a.begin()+t+k);
    b = Mul(b, Inverse(q), k);
    rep(i, 0, k) q[i] = mul(add(q[i], b[i]), (mod+1)/2);
  }
  q.insert(q.begin(), t/2, 0);
  q.resize(n); return q;
} // b86435
Poly Derivative(Poly a) {
  int n = sz(a);
  Poly res(n - 1);
  rep(i, 0, n - 1)
    res[i] = mul(a[i + 1], i + 1);
  return res;
} // 1d43f2
Poly Integral(Poly a) {
  int n = sz(a);
  Poly res(n + 1);
  rep(i, 1, n+1)
    res[i] = i == 1 ? 1 : mul(mod - mod/i, res[mod%i]);
  rep(i, 1, n+1) res[i] = mul(a[i-1], res[i]);
  return res;
} // 04ea89
Poly Ln(Poly a) {
  // O(NlogN), a[0] = 1
  int n = sz(a);
  if (n == 1) return {0};
  Poly d = Derivative(a);
  a.pop_back();
  return Integral(Mul(d, Inverse(a), n - 1));
} // 377d20
Poly Exp(Poly a) {
  // O(NlogN), a[0] = 0
  int n = sz(a);
  Poly q(1, 1);
  a[0] = add(a[0], 1);
  for (int m = 1; m < n; m <<= 1) {
    if (n < m * 2) a.resize(m * 2);
    Poly g(a.begin(), a.begin() + m * 2), h(all(q));
    h.resize(m * 2), h = Ln(h);
    rep(i, 0, m * 2)
      g[i] = sub(g[i], h[i]);
    q = Mul(g, q, m * 2);
  }
  q.resize(n);
  return q;
} // d64cce
Poly PolyPow(Poly a, ll k) {
  int n = sz(a), m = 0; if (!n) return a;
  Poly ans(n, 0);
  while (m < n && a[m] == 0) m++;
  if (k && m && (k >= n || k * m >= n)) return ans;
  if (m == n || !k) return ans[0] = 1, ans;
  int lead = m * k;
  Poly b(a.begin() + m, a.end());
  ll base = Pow(b[0], k), inv = Pow(b[0], mod - 2);
  rep(i, 0, n - m)
    b[i] = mul(b[i], inv);
  b = Ln(b);
  rep(i, 0, n - m)
    b[i] = mul(b[i], k % mod);
  b = Exp(b);
  for (int i = lead; i < n; ++i)
    ans[i] = mul(b[i - lead], base);
  return ans;
} // 0142a7
struct ProductTree {
  int n; vector<Poly> up;
  ProductTree(const Poly& x): n(sz(x)), up(2*n){
    rep(i, 0, n) up[i+n] = {sub(0, x[i]), 1};
    for(int i = n-1; i > 0; --i)
      up[i] = Mul(up[2*i], up[2*i+1]);
  }
  Poly eval(Poly a){
    if(!n) return {};
    a.pb(0);
    vector<Poly> d(2*n); d[0] = move(a);
    rep(i, 1, 2*n) d[i] = Divide(d[i/2], up[i]).second;
    Poly y(n);
    rep(i, 0, n) y[i] = d[i+n][0];
    return y;
  }
};
Poly Evaluate(Poly a, const Poly& x){
  return ProductTree(x).eval(move(a));
} // 703250
Poly Interpolate(const Poly& x, const Poly& y){
  int n = sz(x); if(!n) return {};
  ProductTree t(x);
  Poly a = t.eval(Derivative(t.up[1]));
  vector<Poly> d(2*n);
  rep(i, 0, n) d[i+n] = {mul(y[i], Pow(a[i], mod-2))};
  for(int i = n-1; i > 0; --i){
    d[i] = Mul(d[2*i], t.up[2*i+1]);
    Poly b = Mul(d[2*i+1], t.up[2*i]);
    rep(j, 0, sz(b)) d[i][j] = add(d[i][j], b[j]);
  }
  return d[1];
} // fe80ba
Poly TaylorShift(Poly a, ll c) {
  // return sum a_i(x + c)^i;
  int n = sz(a); if(!n) return {};
  Poly b(n), inv(n); ll f = 1, w = 1;
  rep(i, 0, n) a[i] = mul(a[i], f), f = mul(f, i+1);
  f = Pow(f, mod-2);
  for(int i = n; i--;) inv[i] = f = mul(f, i+1);
  rep(i, 0, n) b[i] = mul(inv[i], w), w = mul(w, c);
  reverse(all(a));
  a = Mul(a, b, n), reverse(all(a));
  rep(i, 0, n) a[i] = mul(a[i], inv[i]);
  return a;
} // a8a618
