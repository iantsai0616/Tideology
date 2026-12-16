#include "../utilities/template.h"
#include "../../content/graph/ManhattanMST.h"

signed main(){
  mt19937_64 rng(197);
  ManhattanMST mst;
  rep(test, 0, 30000){
    int n = rng()%31;
    vector<pair<ll,ll>> p(n);
    for(auto& [x,y] : p){
      x = ll(rng()%17)-8; y = ll(rng()%17)-8;
      switch(test%6){
        case 0: y = x; break;
        case 1: y = -x; break;
        case 2: x = 0; break;
        case 3: x *= 10000000000LL; y *= 10000000000LL; break;
        case 4: x %= 2; y %= 2; break;
      }
    }
    auto dist = [&](int a, int b){
      return abs(p[a].F-p[b].F) + abs(p[a].S-p[b].S);
    };
    auto e = mst.build(p);
    assert(sz(e) == (n ? n-1 : 0));
    UF uf(n); ll cost = 0;
    for(auto [w,u,v] : e){
      assert(0<=u && u<n && 0<=v && v<n);
      assert(uf.join(u,v) && w == dist(u,v));
      cost += w;
    }
    if(!n) continue;
    vector<ll> d(n, LLONG_MAX); d[0] = 0;
    vi used(n);
    rep(i, 0, n){
      int u = -1;
      rep(v, 0, n) if(!used[v] && (u<0 || d[v]<d[u])) u = v;
      cost -= d[u]; used[u] = 1;
      rep(v, 0, n) d[v] = min(d[v],dist(u,v));
    }
    assert(!cost);
  }
  cout << "Tests passed!\n";
}
