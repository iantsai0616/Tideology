#include "../utilities/template.h"
#include "../../content/numerical/NumberTheoreticTransform.h"
ll QuadraticResidue(ll, ll){ return -1; } // Sqrt / TaylorShift not tested here
vector<ll> fac(1, 1), facp(1, 1);
#include "../../content/numerical/Operation.h"

ll naiveRec(Poly S, Poly tr, ll k){ // LinearRecurrence.h, mod 998244353
  int n = sz(tr);
  auto combine = [&](Poly a, Poly b){
    Poly res(n * 2 + 1);
    rep(i, 0, n+1) rep(j, 0, n+1) res[i + j] = (res[i + j] + a[i] * b[j]) % mod;
    for(int i = 2 * n; i > n; --i) rep(j, 0, n) res[i - 1 - j] = (res[i - 1 - j] + res[i] * tr[j]) % mod;
    res.resize(n + 1); return res;
  };
  Poly pol(n + 1), e(pol); pol[0] = e[1] = 1;
  for(++k; k; k /= 2){ if(k % 2) pol = combine(pol, e); e = combine(e, e); }
  ll res = 0; rep(i, 0, n) res = (res + pol[i + 1] * S[i]) % mod;
  return res;
}
int main(){
  mt19937_64 rng(2);
  auto rnd = [&](ll m){ return (ll)(rng() % (uint64_t)m); };
  rep(it, 0, 3000){
    int d = (int)rnd(30) + 1, mode = (int)rnd(5);
    Poly a(d), c(d);
    rep(i, 0, d) a[i] = mode == 0 ? 0 : rnd(mod), c[i] = mode == 1 ? 0 : (mode == 2 ? rnd(3) : rnd(mod));
    Poly s = a;
    while(sz(s) < 300){ ll v = 0; rep(j, 0, d) v = (v + c[j] * s[sz(s) - 1 - j]) % mod; s.pb(v); }
    rep(t, 0, 5){ ll k = rnd(300); assert(kthTerm(a, c, k) == s[k]); }
    ll k = it % 3 ? rnd((ll)1e18 + 1) : (ll)1e18;
    assert(kthTerm(a, c, k) == naiveRec(a, c, k));
  }
  rep(it, 0, 5){
    int d = 200 + (int)rnd(300); Poly a(d), c(d);
    rep(i, 0, d) a[i] = rnd(mod), c[i] = rnd(mod);
    ll k = rnd((ll)1e18 + 1);
    assert(kthTerm(a, c, k) == naiveRec(a, c, k));
  }
  assert(kthTerm({0, 1}, {1, 1}, 90) == 2880067194370816120LL % mod);
  cout << "Tests passed!" << endl;
}
