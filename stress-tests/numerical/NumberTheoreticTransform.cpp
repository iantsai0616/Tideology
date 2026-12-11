#include "../utilities/template.h"
#ifdef TEST_WIDE
#define int long long
#endif
#include "../../content/numerical/NumberTheoreticTransform.h"

vector<ll> naive(const vector<ll>& a, const vector<ll>& b){
  vector<ll> c(sz(a) + sz(b) - 1);
  rep(i, 0, sz(a)) rep(j, 0, sz(b)) c[i + j] = (c[i + j] + a[i] * b[j]) % mod;
  return c;
}
vector<ll> conv(vector<ll> a, vector<ll> b){ // same as Mul in Operation.h
  int m = sz(a) + sz(b) - 1, n = 1;
  while(n < m) n <<= 1;
  a.resize(n), b.resize(n);
  ntt(a), ntt(b);
  rep(i, 0, n) a[i] = mul(a[i], b[i]);
  ntt(a, true), a.resize(m);
  return a;
}
signed main(){
  mt19937_64 rng(1);
  auto rnd = [&]{ return (ll)(rng() % (unsigned long long)mod); };
  for(int n = 1; n <= 512; n *= 2){ // forward = DFT with root G^((mod-1)/n), natural order; inverse undoes it
    vector<ll> a(n); for(ll& x : a) x = rnd();
    vector<ll> b = a; ntt(b);
    ll wn = Pow(G, (mod - 1) / n);
    rep(k, 0, n){
      ll s = 0, wk = Pow(wn, k), p = 1;
      rep(i, 0, n) s = (s + a[i] * p) % mod, p = p * wk % mod;
      assert(s == b[k]);
    }
    for(ll x : b) assert(0 <= x && x < mod);
    ntt(b, true); assert(b == a);
  }
  vector<int> sizes{1, 2, 3, 59, 63, 64, 65, 127, 128, 129, 257};
  for(int n : sizes) for(int m : sizes){
    vector<ll> a(n), b(m); for(ll& x : a) x = rnd(); for(ll& x : b) x = rnd();
    assert(conv(a, b) == naive(a, b));
  }
  rep(it, 0, 2000){
    int n = (int)(rng() % 300) + 1, m = (int)(rng() % 300) + 1;
    vector<ll> a(n), b(m); for(ll& x : a) x = rnd(); for(ll& x : b) x = rnd();
    assert(conv(a, b) == naive(a, b));
  }
  for(ll v : {0LL, 1LL, mod - 1}){
    vector<ll> a(257, v), b(129, v);
    assert(conv(a, b) == naive(a, b));
  }
  int n = 1 << 18, m = 61; // big: all-ones convolution
  vector<ll> a(n, 1), b(m, 1), c = conv(a, b);
  assert(sz(c) == n + m - 1);
  rep(i, 0, sz(c)) assert(c[i] == min({(ll)i + 1, (ll)m, (ll)(n + m - 1 - i)}));
  cout << "Tests passed!" << endl;
}
