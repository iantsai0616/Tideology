#include "../utilities/template.h"
#include "../../content/graph/Centroid.h"

int main(){
  mt19937 rng(7);
  rep(it, 0, 3000){
    int n = rng()%60+1; Centroid c(n); vector<vi> g(n);
    rep(i, 1, n){ int p = rng()%i; if(rng()%3==0) p = i-1; c.addEdge(p, i), g[p].pb(i), g[i].pb(p); }
    vi seen(n), depth(n, -1); int calls = 0;
    auto calc = [&](int u, int m){
      calls++; assert(!seen[u]); seen[u] = 1;
      depth[u] = c.fa[u] == -1 ? 0 : depth[c.fa[u]] + 1;
      assert(c.fa[u] == -1 || seen[c.fa[u]]);
      int tot = 1, mx = 0;
      for(int v : g[u]) if(c.fa[v] == -2){
        int cnt = 0; vi st{v}; set<int> vis{u, v};
        while(sz(st)){ int x = st.back(); st.pop_back(); cnt++;
          for(int y : g[x]) if(c.fa[y] == -2 && !vis.count(y)) vis.insert(y), st.pb(y); }
        tot += cnt, mx = max(mx, cnt);
      }
      assert(tot == m && 2 * mx <= m);
    };
    c.go(0, n, calc);
    assert(calls == n);
    rep(v, 0, n) assert((1 << depth[v]) <= n);
  }
  int n = 50000; Centroid c(n); rep(i, 1, n) c.addEdge(i - 1, i);
  long long work = 0; auto calc = [&](int, int m){ work += m; };
  c.go(0, n, calc); assert(work < 20LL * n);
  cout << "Tests passed!\n";
}
