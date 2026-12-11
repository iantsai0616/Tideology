#include "../utilities/template.h"
#include "../../content/graph/TreeHash.h"

string canon(vector<vi>& g, int u, int p){
  vector<string> c; for(int v : g[u]) if(v != p) c.push_back(canon(g, v, u));
  sort(all(c)); string s = "("; for(auto& x : c) s += x; return s + ")";
}
string ucanon(vector<vi>& g){
  string b = "~"; for(int c : centroids(g)) b = min(b, canon(g, c, -1)); return b;
}
int main(){
  mt19937 rng(13);
  rep(it, 0, 20000){
    auto gen = [&](int n){ vector<vi> g(n); rep(i, 1, n){ int p = rng()%i; g[i].push_back(p), g[p].push_back(i); } return g; };
    int n = rng()%9+1; auto g = gen(n), h = gen(n);
    vi P(n); iota(all(P), 0); shuffle(all(P), rng);
    vector<vi> g2(n); rep(u, 0, n) for(int v : g[u]) g2[P[u]].push_back(P[v]);
    assert(unrootedHash(g) == unrootedHash(g2));
    assert((unrootedHash(g) == unrootedHash(h)) == (ucanon(g) == ucanon(h)));
    assert((treeHash(g, 0) == treeHash(h, 0)) == (canon(g, 0, -1) == canon(h, 0, -1)));
    vi r1(n), r2(n); ahu(g, r1, 0), ahu(h, r2, 0);
    rep(i, 0, n) rep(j, 0, n){
      auto par = [&](vector<vi>& G, int root){ vi p(n, -1); vi st{root}; vector<bool> vis(n); vis[root] = 1;
        while(sz(st)){ int u = st.back(); st.pop_back(); for(int v : G[u]) if(!vis[v]) vis[v] = 1, p[v] = u, st.push_back(v); } return p; };
      vi p1 = par(g, 0), p2 = par(h, 0);
      assert((r1[i] == r2[j]) == (canon(g, i, p1[i]) == canon(h, j, p2[j])));
    }
  }
  cout << "Tests passed!\n";
}
