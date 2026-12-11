#include "../utilities/template.h"

#include "../../content/numerical/FastFourierTransformMod.h"

ll M = 1000000007; // runtime modulus

vl simpleConv(vl a, vl b){
  if(a.empty() || b.empty()) return {};
  int s = sz(a) + sz(b) - 1;
  vl c(s);
  rep(i, 0, sz(a)) rep(j, 0, sz(b))
    c[i+j] = (c[i+j] + (ll)a[i] * b[j]) % M;
  for(auto &x: c) if(x < 0) x += M;
  return c;
}

int ra(){
  static unsigned X;
  X *= 123671231;
  X += 1238713;
  X ^= 1237618;
  return (X >> 1);
}

int main(){
  vl a, b;
  rep(it, 0, 6000){
    a.resize(ra() % 100);
    b.resize(ra() % 100);
    for(auto &x: a) x = ra() % M;
    for(auto &x: b) x = ra() % M;
    auto v1 = simpleConv(a, b);
    auto v2 = convMod(a, b, M);
    assert(v1 == v2);
  }
  for(ll m : {1LL, 2LL, 3LL, 998244353LL, 1000000007LL, 1LL << 30, (1LL << 31) - 1, 1LL << 31, 2147483646LL}){
    M = m;
    rep(it, 0, 300){
      a.resize(ra() % 70 + 1), b.resize(ra() % 70 + 1);
      for(auto &x: a) x = (ll)((unsigned)ra() * 2654435761ULL % (unsigned long long)M);
      for(auto &x: b) x = (ll)((unsigned)ra() * 40503ULL % (unsigned long long)M);
      if(it == 0) for(auto &x: a) x = M - 1;
      assert(simpleConv(a, b) == convMod(a, b, M));
    }
  }
  M = 1000000007;
  int n = 1 << 18;
  a.assign(n, M-1); b.assign(n, M-1);
  auto c = convMod(a, b, M);
  rep(i, 0, sz(c)) assert(c[i] == min(i+1, 2*n-1-i));
  n = 1 << 19; a.resize(n); b.resize(n);
  for(ll &x : a) x = ra()%M;
  for(ll &x : b) x = ra()%M;
  c = convMod(a, b, M);
  rep(s, 0, 200){
    int k = (ll)s*(sz(c)-1)/199; ll ans = 0;
    for(int i = max(0, k-n+1); i <= min(n-1, k); i++)
      ans = (ans+a[i]*b[k-i])%M;
    assert(c[k] == ans);
  }
  cout<<"Tests passed!"<<endl;
}
