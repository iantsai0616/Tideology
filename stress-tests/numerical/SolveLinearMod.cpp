#include "../utilities/template.h"
#include "../utilities/random.h"

#include "../../content/numerical/SolveLinearMod.h"

typedef vector<vector<ll>> Mat;
ll rnd(ll hi){ return (ll)randRange((uint64_t)hi); }
int rankOf(Mat A){ // independent plain elimination
  int n = sz(A), m = n ? sz(A[0]) : 0, r = 0;
  rep(c, 0, m){
    int p = -1;
    rep(i, r, n) if(A[i][c]){ p = i; break; }
    if(p < 0) continue;
    swap(A[p], A[r]);
    ll v = ginv(A[r][c]);
    rep(i, r + 1, n) if(A[i][c]){
      ll f = A[i][c] * v % mod;
      rep(j, c, m) A[i][j] = ((A[i][j] - f * A[r][j]) % mod + mod) % mod;
    }
    if(++r == n) break;
  }
  return r;
}
vector<ll> mulv(const Mat& A, const vector<ll>& x){
  vector<ll> y(sz(A));
  rep(i, 0, sz(A)) rep(j, 0, sz(x)) y[i] = (y[i] + A[i][j] * x[j]) % mod;
  return y;
}

int main(){
  rep(it, 0, 20000){
    int big = it % 10 == 0 ? 40 : 9;
    int n = randRange(1, big), m = randRange(1, big), mode = randRange(0, 4);
    ll lim = mode == 0 ? 2 : mode == 1 ? 3 : mod;
    Mat A(n, vector<ll>(m));
    if(mode == 3){ // low rank: A = B C with inner dim k
      int k = randRange(0, min(n, m) + 1);
      Mat B(n, vector<ll>(k)), C(k, vector<ll>(m));
      for(auto& r : B) for(ll& x : r) x = rnd(mod);
      for(auto& r : C) for(ll& x : r) x = rnd(mod);
      rep(i, 0, n) rep(j, 0, m) rep(t, 0, k) A[i][j] = (A[i][j] + B[i][t] * C[t][j]) % mod;
    } else for(auto& r : A) for(ll& x : r) x = rnd(lim);
    if(randRange(0, 4) == 0) A[randRange(n)] = A[randRange(n)]; // duplicate a row
    vector<ll> b(n), xs(m);
    bool planted = randRange(0, 2);
    if(planted){ for(ll& x : xs) x = rnd(lim); b = mulv(A, xs); }
    else for(ll& x : b) x = rnd(lim);

    int rA = rankOf(A);
    Mat Ab = A; rep(i, 0, n) Ab[i].pb(b[i]);
    bool solvable = rankOf(Ab) == rA;
    auto res = gaussSolve(A, b, m);
    if(sz(res) == 0){
      if(solvable){ cerr << "said no solution, but there is one" << endl; return 1; }
      continue;
    }
    if(!solvable){ cerr << "returned a solution to an inconsistent system" << endl; return 1; }
    if(sz(res) - 1 != m - rA){ cerr << "wrong dimension" << endl; return 1; }
    if(mulv(A, res[0]) != b){ cerr << "x is not a solution" << endl; return 1; }
    Mat D(res.begin() + 1, res.end());
    for(auto& d : D){
      if(sz(d) != m || mulv(A, d) != vector<ll>(n)){ cerr << "basis vector not in kernel" << endl; return 1; }
      for(ll v : d) if(v < 0 || v >= mod){ cerr << "value out of range" << endl; return 1; }
    }
    if(sz(D) && rankOf(D) != sz(D)){ cerr << "basis not independent" << endl; return 1; }
  }
  cout << "Tests passed!" << endl;
}
