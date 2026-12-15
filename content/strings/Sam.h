/**
 * Author: Astra (Milmon's blog)
 * Source: https://qoj.ac/blog/milmon/blog/9836
 * Description: General suffix automaton of strings over 'a'..'z' (no separators). Root 1,
 *  ch[u][c] = 0: no edge, fa = suffix link. After solve() (once): ord = states by len, cnt[u] =
 *  \#occurrences of state u's substrings over all strings. \#distinct substrings =
 *  $\sum_{u \ge 2}$ len[u] - len[fa[u]].
 * Usage: GSAM a; a.insert(s); a.solve();
 * Time: O(26 N)
 * Status: stress-tested
 */
#pragma once

struct GSAM {
  vector<array<int32_t, 26>> ch{{}, {}};
  vi len{0, 0}, fa{0, 0}, cnt{0, 0}, ord;
  int add(int p, int c){
    int q = ch[p][c], l = len[p] + 1, u = sz(len);
    if(len[q] == l) return q;
    ch.pb(ch[q]), len.pb(l), fa.pb(fa[q]), cnt.pb(0);
    for(; p && ch[p][c] == q; p = fa[p]) ch[p][c] = u;
    if(q) fa[q] = u;
    else fa[u] = p ? add(p, c) : 1;
    return u;
  }
  void insert(const string& s){
    int p = 1;
    for(char c : s) p = add(p, c - 'a'), cnt[p]++;
  }
  void solve(){
    int n = sz(len); vi b(n); ord.resize(n);
    for(int l : len) b[l]++;
    rep(i, 1, n) b[i] += b[i-1];
    for(int i = n; i--;) ord[--b[len[i]]] = i;
    for(int i = sz(ord); --i > 1;)
      cnt[fa[ord[i]]] += cnt[ord[i]];
  }
}; // 37ff6e
