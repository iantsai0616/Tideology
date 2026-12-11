#include "../utilities/template.h"
#include "../../content/graph/C3C4.h"

int main(){
  mt19937 rng(5);
  rep(it, 0, 3000){
    int n = rng()%9+1, p = rng()%101;
    vector<vi> g(n); vector<vector<bool>> A(n, vector<bool>(n));
    rep(i, 0, n) rep(j, 0, i) if(int(rng()%100) < p) g[i].push_back(j), g[j].push_back(i), A[i][j] = A[j][i] = 1;
    C3C4 c(g); set<vi> seen; ll t = 0;
    c.triangles([&](int a, int b, int d){ vi v{a, b, d}; sort(all(v)); assert(A[a][b] && A[b][d] && A[a][d]); assert(seen.insert(v).second); });
    rep(a, 0, n) rep(b, 0, a) rep(d, 0, b) t += A[a][b] && A[b][d] && A[a][d];
    assert(sz(seen) == t);
    ll q = 0; vi P(n); iota(all(P), 0);
    rep(a, 0, n) rep(b, 0, n) rep(d, 0, n) rep(e, 0, n){
      if(a == b || a == d || a == e || b == d || b == e || d == e) continue;
      q += A[a][b] && A[b][d] && A[d][e] && A[e][a];
    }
    assert(c.c4() == q / 8);
  }
  cout << "Tests passed!\n";
}
