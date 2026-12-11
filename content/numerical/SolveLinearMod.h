/**
 * Author: Tideology
 * Date: 2026-12-11
 * License: CC0
 * Description: Solves $Ax = b$ ($n \times m$) mod prime mod by Gauss-Jordan. Returns \{\} if no solution,
 *  else \{x, $d_1, \ldots, d_R$\}: all solutions are $x + \sum t_i d_i$, $R = m - \text{rank}$ (\#solutions $= mod^R$).
 *  For doubles: T = double, gmul = a*b, gsub = a-f*b, ginv = 1/a, gw = abs(a) > eps ? abs(a) : 0.
 * Time: O(nm \min(n, m))
 * Status: stress-tested, Library Checker system\_of\_linear\_equations
 */
#pragma once

const ll mod = 998244353; /** exclude-line */
typedef ll T;
T gmul(T a, T b){ return a * b % mod; }
T gsub(T a, T f, T b){ return ((a - f * b) % mod + mod) % mod; } // a - f*b
T ginv(T a){ T r = 1; for(ll e = mod - 2; e; e /= 2, a = gmul(a, a)) if(e & 1) r = gmul(r, a); return r; }
double gw(T a){ return a != 0; } // pivot weight, 0 means zero

vector<vector<T>> gaussSolve(vector<vector<T>> A, vector<T> b, int m){
  int n = sz(A), r = 0; vi piv;
  rep(i, 0, n) A[i].pb(b[i]);
  rep(c, 0, m){
    if(r == n) break;
    int p = r;
    rep(i, r, n) if(gw(A[i][c]) > gw(A[p][c])) p = i;
    if(!gw(A[p][c])) continue;
    swap(A[r], A[p]);
    T v = ginv(A[r][c]);
    rep(j, c, m + 1) A[r][j] = gmul(A[r][j], v);
    rep(i, 0, n) if(i != r && gw(A[i][c])){
      T f = A[i][c];
      rep(j, c, m + 1) A[i][j] = gsub(A[i][j], f, A[r][j]);
    }
    piv.pb(c), r++;
  }
  rep(i, r, n) if(gw(A[i][m])) return {};
  vector<vector<T>> res(1, vector<T>(m));
  vector<bool> isp(m);
  rep(i, 0, r) res[0][piv[i]] = A[i][m], isp[piv[i]] = 1;
  rep(c, 0, m) if(!isp[c]){
    vector<T> d(m); d[c] = 1;
    rep(i, 0, r) d[piv[i]] = gsub(0, A[i][c], 1);
    res.pb(d);
  }
  return res;
}
