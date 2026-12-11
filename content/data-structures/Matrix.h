/**
 * Author: Ulf Lundstrom
 * Date: 2009-08-03
 * License: CC0
 * Source: My head
 * Description: $N \times N$ matrix over T: A*B, A*v, $A^p$ ($p \ge 0$). d starts at 0;
 *  no modulo, so use a mod-int T.
 * Usage: Matrix<int, 3> A; A.d[0][1] = 1;
 *  array<int, 3> v{1, 2, 3}; v = (A^k) * v; // ^ needs ()
 * Time: O(N^3) per product, O(N^3 \log p) for $A^p$
 * Status: tested
 */
#pragma once

template<class T, int N> struct Matrix {
  typedef Matrix M;
  array<array<T, N>, N> d{};
  M operator*(const M& m) const {
    M a;
    rep(i, 0, N) rep(k, 0, N)
      rep(j, 0, N) a.d[i][j] += d[i][k]*m.d[k][j];
    return a;
  }
  array<T, N> operator*(const array<T, N>& vec) const {
    array<T, N> ret{};
    rep(i, 0, N) rep(j, 0, N) ret[i] += d[i][j] * vec[j];
    return ret;
  }
  M operator^(ll p) const {
    assert(p >= 0);
    M a, b(*this);
    rep(i, 0, N) a.d[i][i] = 1;
    while(p){
      if(p&1) a = a*b;
      b = b*b;
      p >>= 1;
    }
    return a;
  }
};
