#include "../utilities/template.h"
#include "../../content/strings/Sam.h"

int main(){
  mt19937 rng(1);
  rep(it, 0, 5000){
    int k = rng()%5+1; vector<string> s(k);
    for(string& t : s){ int m = rng()%8+1; while(m--) t += char('a'+rng()%3); }
    GSAM a; for(auto& t : s) a.insert(t); a.solve();
    set<string> all;
    for(auto& t : s) rep(l, 0, sz(t)) rep(r, l+1, sz(t)+1){
      string p = t.substr(l, r-l); all.insert(p); int u = 1;
      for(char c : p) u = a.ch[u][c-'a'], assert(u);
      int cnt = 0;
      for(auto& z : s) for(size_t q = z.find(p); q != string::npos; q = z.find(p, q+1)) ++cnt;
      assert(a.cnt[u] == cnt);
    }
    ll d = 0; rep(u, 2, sz(a.len)) d += a.len[u] - a.len[a.fa[u]];
    assert(d == sz(all));
    int tot = 0; for(auto& t : s) tot += sz(t);
    assert(sz(a.len) <= 2 * tot + 2);
  }
  GSAM a; string t(1000000, 'a'); rep(i, 0, sz(t)) t[i] += rng()%26;
  a.insert(t); a.insert(t.substr(500000)); a.solve();
  cout << "Tests passed!\n";
}
