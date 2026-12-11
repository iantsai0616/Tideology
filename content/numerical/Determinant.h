/**
 * Author: Simon Lindholm, Unknown
 * Date: 2016-09-06
 * License: CC0
 * Source: folklore
 * Description: Determinant. T = double: partial pivoting. T = ll: answer mod any m
 *  (composite OK, $m^2 <$ 9e18) by gcd row steps, no inverses needed.
 * Usage: det(vector<vector<double>> a); det(vector<vector<ll>> a, m);
 * Time: $O(N^3)$, ll version $O(N^3 + N^2 \log m)$
 * Status: stress-tested
 */
#pragma once

template<class T> T det(vector<vector<T>> a, ll m = 0){
  constexpr bool I = is_integral_v<T>;
  int n = sz(a); T r = 1;
  if constexpr(I) for(auto& v : a) for(T& x : v) x %= m;
  rep(i, 0, n){
    rep(j, i+1, n){
      if constexpr(I) while(a[j][i]){ // gcd step
        T t = a[i][i] / a[j][i];
        rep(k, i, n) a[i][k] = (a[i][k] - a[j][k] * t) % m;
        swap(a[i], a[j]), r = -r;
      }
      else if(fabs(a[j][i]) > fabs(a[i][i])) swap(a[i], a[j]), r = -r;
    }
    r = r * a[i][i]; if constexpr(I) r %= m;
    if(r == 0) return 0;
    if constexpr(!I) rep(j, i+1, n){
      T v = a[j][i] / a[i][i];
      if(v != 0) rep(k, i+1, n) a[j][k] -= v * a[i][k];
    }
  }
  if constexpr(I) r = (r + m) % m;
  return r;
}
