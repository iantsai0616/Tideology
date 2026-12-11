/**
 * Author: Tideology
 * Description: 2D segment tree, iterative. set(x, y, v): a[x][y] = v; query(x0, x1, y0, y1):
 *  f over $[x_0, x_1) \times [y_0, y_1)$. f must be associative and commutative (sum, max, gcd,
 *  xor ...). For point add, set to query(x, x+1, y, y+1) + v. Memory $4NM$.
 * Usage: Seg2D st(n, m); st.set(x, y, 5); st.query(0, n, 0, m);
 * Time: O(\log N \log M) per operation
 * Status: stress-tested
 */
#pragma once

struct Seg2D {
  typedef ll T;
  static constexpr T unit = 0;
  T f(T a, T b){ return a + b; }
  int n, m; vector<vector<T>> s;
  Seg2D(int n_, int m_) : n(n_), m(m_), s(2*n_, vector<T>(2*m_, unit)){}
  void set(int x, int y, T v){
    x += n, y += m, s[x][y] = v;
    for(int j = y; j >>= 1;) s[x][j] = f(s[x][2*j], s[x][2*j+1]);
    for(int i = x; i >>= 1;) for(int j = y; j; j >>= 1)
      s[i][j] = f(s[2*i][j], s[2*i+1][j]);
  }
  T row(int i, int l, int r){
    T a = unit, b = unit;
    for(l += m, r += m; l < r; l >>= 1, r >>= 1){
      if(l & 1) a = f(a, s[i][l++]);
      if(r & 1) b = f(s[i][--r], b);
    }
    return f(a, b);
  }
  T query(int x0, int x1, int y0, int y1){
    T a = unit, b = unit;
    for(x0 += n, x1 += n; x0 < x1; x0 >>= 1, x1 >>= 1){
      if(x0 & 1) a = f(a, row(x0++, y0, y1));
      if(x1 & 1) b = f(row(--x1, y0, y1), b);
    }
    return f(a, b);
  }
};
