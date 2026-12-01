#include "../utilities/template.h"
#include "../../content/graph/KShortestWalk.h"

int main(){
  mt19937 rng(3);
  rep(z, 0, 20000){ // compare with best-first enumeration of every walk that can still reach t
    int n = rng() % 6 + 1, m = rng() % 11, s = rng() % n, t = rng() % n, k = rng() % 12 + 1;
    vector<array<ll, 3>> E(m); for(auto &e : E) e = {rng() % n, rng() % n, rng() % 4 + 1};
    vector<int> ok(n); ok[t] = 1;
    rep(it, 0, n) for(auto &e : E) if(ok[e[1]]) ok[e[0]] = 1;
    vector<ll> want; typedef pair<ll, int> T;
    priority_queue<T, vector<T>, greater<T>> pq; if(ok[s]) pq.push({0, s});
    while(sz(pq) && sz(want) < k){
      auto [c, u] = pq.top(); pq.pop();
      if(u == t) want.pb(c);
      for(auto &e : E) if(e[0] == u && ok[e[1]]) pq.push({c + e[2], (int)e[1]});
    }
    want.resize(k, -1);
    assert(kShortest(n, E, s, t, k) == want);
  }
  cout << "Tests passed!\n";
}
