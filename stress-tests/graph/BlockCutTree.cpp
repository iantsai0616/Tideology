#include "../utilities/template.h"
#include "../../content/graph/BiconnectedComponents.h"
#include "../../content/graph/BlockCutTree.h"

int main(){
  mt19937 rng(5);
  rep(it, 0, 20000){
    int n = rng()%12+1, m = rng()%20; vector<pii> ed(m);
    for(auto& [a, b] : ed) a = rng()%n, b = rng()%n;
    BCC x(n); BlockCut y(n);
    for(auto [a, b] : ed) x.add_edge(a, b), y.addEdge(a, b);
    x.build(); y.build();
    multiset<vi> A, B;
    { vi par0(sz(y.t), -1); rep(v, 0, sz(y.t)) for(int c : y.t[v]) par0[c] = v;
      rep(v, 0, n){ bool cut = sz(y.t[v]) && (par0[v] >= 0 || sz(y.t[v]) >= 2); assert(cut == x.is_cut(v)); } }
    rep(k, 0, x.nbcc){ vi c = x.comp[k]; sort(all(c)); c.erase(unique(all(c)), c.end()); if(sz(c) > 1) A.insert(c); }
    vi par(sz(y.t), -1);
    rep(v, 0, sz(y.t)) for(int c : y.t[v]) assert(par[c] == -1), par[c] = v, assert((v < n) != (c < n));
    rep(k, n, sz(y.t)){
      assert(par[k] >= 0); vi c = y.t[k]; c.pb(par[k]); sort(all(c));
      assert(unique(all(c)) == c.end()); B.insert(c);
    }
    if(A != B){ printf("n=%d\n", n); for(auto [a,b]:ed) printf("%d-%d ", a, b); puts(""); for(auto& c:A){for(int v:c)printf("%d ",v);printf("| ");} puts(""); for(auto& c:B){for(int v:c)printf("%d ",v);printf("| ");} puts(""); return 1; }
  }
  int n = 50000; BlockCut y(n);
  rep(i, 1, n) y.addEdge(i - 1, i);
  y.build(); assert(sz(y.t) == 2 * n - 1);
  cout << "Tests passed!\n";
}
