#include "../utilities/template.h"
#include "../../content/various/RerootDP.h"

struct T {
  ll n = 0, sum = 0;
  T operator+(T b) const { return {n + b.n, sum + b.sum}; }
  T operator+(int w) const { return {n, sum + n*w}; }
};

int main(){
  mt19937 rng(15);
  rep(it, 0, 10000){
    int n = rng()%40;
    vector<vector<pii>> g(n);
    vector<T> a(n);
    rep(i, 0, n){
      a[i].n = rng()%10;
      if(i){
        int p = rng()%i;
        g[p].pb({i, int(rng()%100)});
        g[i].pb({p, int(rng()%100)});
      }
    }
    for(auto& v : g) shuffle(all(v), rng);
    auto ans = reroot(g, a);
    assert(sz(ans) == n);
    rep(r, 0, n){
      ll sum = 0;
      auto dfs = [&](auto&& self, int u, int p, ll d)->void{
        sum += d*a[u].n;
        for(auto [v, w] : g[u]) if(v != p) self(self, v, u, d+w);
      };
      dfs(dfs, r, -1, 0);
      assert(ans[r].sum == sum);
    }
  }
  cout << "Tests passed!\n";
}
