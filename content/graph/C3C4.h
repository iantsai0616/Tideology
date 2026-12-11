/**
 * Author: Tideology
 * Description: Simple undirected graph. Rank vertices by (degree, id); triangles(f) calls
 *  f(a, b, c) once per triangle (rk a > b > c), c4() counts 4-cycles.
 * Usage: C3C4 c(g); c.triangles(f); ll k = c.c4(); // f(int a, int b, int c)
 * Time: O(M \sqrt M)
 * Status: stress-tested
 */
#pragma once

struct C3C4 {
  int n; vector<vi> g, h;
  bool lt(int a, int b){
    return pii(sz(g[a]), a) < pii(sz(g[b]), b); }
  C3C4(vector<vi>& G) : n(sz(G)), g(G), h(n){ rep(u, 0, n)
    for(int v : g[u]) if(lt(v, u)) h[u].push_back(v); }
  template<class F> void triangles(F f){
    vi vis(n);
    rep(a, 0, n){
      for(int c : h[a]) vis[c] = 1;
      for(int b : h[a]) for(int c : h[b]) if(vis[c]) f(a, b, c);
      for(int c : h[a]) vis[c] = 0;
    }
  } // 843360
  ll c4(){
    ll r = 0; vi cnt(n);
    rep(a, 0, n){
      for(int b:h[a]) for(int c:g[b]) if(lt(c,a)) r += cnt[c]++;
      for(int b:h[a]) for(int c:g[b]) cnt[c] = 0;
    }
    return r;
  }
}; // 563e0b
