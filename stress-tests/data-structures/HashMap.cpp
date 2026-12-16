#include "../utilities/template.h"
#include <bits/extc++.h>
#include "../../content/data-structures/HashMap.h"

int main(){
  mt19937_64 rng(42);
  map<ll,int> m;
  for(ll x : {LLONG_MIN, -1LL, 0LL, LLONG_MAX}) h[x] = m[x] = 1;
  rep(i, 0, 120000) h[(ll)i<<24] = m[(ll)i<<24] = i;
  rep(i, 0, 300000){
    ll x = rng()%2 ? (ll)rng() : (ll)(rng()%120000)<<24;
    if(rng()%3) ++h[x], ++m[x];
    else h.erase(x), m.erase(x);
    assert(h.size() == m.size());
    assert((h.find(x) == h.end()) == (m.find(x) == m.end()));
  }
  for(auto [x,y] : h) assert(m.at(x) == y);
  cout << "Tests passed!\n";
}
