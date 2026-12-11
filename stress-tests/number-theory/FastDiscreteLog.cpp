#include "../utilities/template.h"
#include "../utilities/random.h"

#include "../../content/number-theory/FastDiscreteLog.h"

ll pw(ll b, ll e, ll p){
  ll r = 1;
  for(b %= p; e; e /= 2, b = b * b % p) if(e & 1) r = r * b % p;
  return r;
}
bool isPrime(ll n){
  if(n < 2) return 0;
  for(ll d = 2; d * d <= n; d++) if(n % d == 0) return 0;
  return 1;
}
bool isRoot(ll g, ll p){
  ll t = p - 1;
  for(ll d = 2; d * d <= t; d++) if(t % d == 0){
    if(pw(g, (p - 1) / d, p) == 1) return 0;
    while(t % d == 0) t /= d;
  }
  return t == 1 || pw(g, (p - 1) / t, p) != 1;
}
ll root(ll p){
  for(ll g = 1;; g++) if(isRoot(g, p)) return g;
}

int main(){
  // every prime below 5000 (every root below 600), every y
  rep(p, 2, 5000) if(isPrime(p)){
    vector<ll> roots;
    rep(g, 1, p) if(isRoot(g, p) && (p < 600 || roots.empty())) roots.pb(g);
    for(ll g : roots){
      FastDLog D(p, g);
      for(ll x = 0, c = 1; x < p - 1; x++, c = c * g % p){
        ll res = D.query(c);
        if(res != x){
          cerr << "FAIL p=" << p << " g=" << g << " y=" << c << " expected " << x << " got " << res << endl;
          return 1;
        }
      }
    }
  }
  // random large primes up to 2^31, random queries
  rep(it, 0, 8){
    ll p;
    do p = (ll)randRange(uint64_t(1) << 31); while(!isPrime(p));
    if(it == 0) p = 2147483647;
    if(it == 1) p = 999999937;
    ll g = root(p);
    FastDLog D(p, g);
    rep(k, 0, 20000){
      ll y = (ll)randRange(uint64_t(p - 1)) + 1, x = D.query(y);
      if(x < 0 || x >= p - 1 || pw(g, x, p) != y){
        cerr << "FAIL p=" << p << " g=" << g << " y=" << y << " got " << x << endl;
        return 1;
      }
    }
  }
  cout << "Tests passed!" << endl;
}
