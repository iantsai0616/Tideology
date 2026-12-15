/**
 * Description: Solves $Ax=b$ over $\mathbb{F}_2$ using bits $[0,m)$. Returns \{rank, x\}, rank $-1$ if impossible.
 * Time: O(N^2M)
 * Status: stress-tested
 */
#pragma once

typedef bitset<1000>bs;

pair<int, bs> solveLinear(vector<bs>A, vi b, int m){
  int n = sz(A), r = 0; vi piv;
  assert(m <= sz(bs()));
  rep(c, 0, m){
    int p = r;
    while(p < n && !A[p][c]) ++p;
    if(p == n) continue;
    swap(A[p], A[r]), swap(b[p], b[r]);
    rep(i, r+1, n) if(A[i][c]) A[i] ^= A[r], b[i] ^= b[r];
    piv.pb(c), r++;
  }
  rep(i, r, n) if(b[i]) return {-1, {}};
  bs x;
  for(int i = r; i--;)
    x[piv[i]] = (b[i] + (A[i] & x).count()) & 1;
  return {r, x};
}
