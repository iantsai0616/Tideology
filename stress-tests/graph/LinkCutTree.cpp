#include "../utilities/template.h"
#include "../../content/graph/LinkCutTree.h"

int main(){
  mt19937 rng(1);
  rep(z, 0, 300){
    int n = rng() % 15 + 1; LCT t(n); vector<set<int>> g(n + 1); vector<ll> val(n + 1);
    auto path = [&](int s, int e){
      vi p(n + 1, -1), q{s}; p[s] = 0;
      for(int k = 0; k < sz(q); ++k) for(int v : g[q[k]]) if(p[v] < 0) p[v] = q[k], q.pb(v);
      vi res; if(p[e] < 0) return res;
      for(int u = e; ; u = p[u]){ res.pb(u); if(u == s) break; }
      return res;
    };
    rep(it, 0, 800){
      int a = rng() % n + 1, b = rng() % n + 1, op = rng() % 6; auto p = path(a, b);
      if(op == 0 && p.empty()) t.link(a, b), g[a].insert(b), g[b].insert(a);
      else if(op == 1 && g[a].count(b)) t.cut(a, b), g[a].erase(b), g[b].erase(a);
      else if(op == 2) val[a] = (int)(rng() % 201) - 100, t.update(a, val[a]);
      else if(op == 3 && !p.empty()){
        int r = rng() % n + 1; vi pa = path(r, a), pb = path(r, b);
        if(pa.empty()) continue;
        reverse(all(pa)), reverse(all(pb));
        int l = r; rep(i, 0, min(sz(pa), sz(pb))) if(pa[i] == pb[i]) l = pa[i]; else break;
        assert(t.lca(r, a, b) == l);
      } else {
        assert(t.connected(a, b) == !p.empty());
        if(!p.empty()){ ll s = 0; for(int u : p) s += val[u]; assert(t.query(a, b) == s); }
      }
    }
  }
  cout << "Tests passed!\n";
}
