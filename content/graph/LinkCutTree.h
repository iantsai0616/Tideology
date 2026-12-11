/**
 * Author: Tideology
 * Description: Link-cut tree (1-based), forest with path sums; other ops: edit up().
 *  Subtree sums: sub = sub[l] + sub[r] + val + vir; in access vir[y] += sub[ch[y][1]] - sub[last];
 *  link: also vir[y] += sub[x] after access(y).
 * Usage: LCT t(n); t.link(u, v); t.cut(u, v);
 *  t.connected(u, v); t.update(u, x); // val[u] = x
 *  t.query(u, v); // sum on the path u-v
 *  t.lca(r, u, v); // with root r
 * Time: O(\log N) amortized
 * Status: stress-tested, Library Checker dynamic\_tree\_vertex\_add\_path\_sum
 */
#pragma once

struct LCT {
  vector<array<int, 2>> ch; vi p, rev; vector<ll> val, sum;
  LCT(int n) : ch(n + 1), p(n + 1), rev(n + 1), val(n + 1), sum(n + 1){}
  bool isRoot(int x){ return ch[p[x]][0] != x && ch[p[x]][1] != x; }
  void up(int x){ sum[x] = sum[ch[x][0]] + val[x] + sum[ch[x][1]]; }
  void push(int x){
    if(rev[x]) for(int c : ch[x]) if(c) swap(ch[c][0], ch[c][1]), rev[c] ^= 1;
    rev[x] = 0;
  }
  void rotate(int x){
    int y = p[x], z = p[y], d = ch[y][1] == x;
    if(!isRoot(y)) ch[z][ch[z][1] == y] = x;
    p[x] = z, ch[y][d] = ch[x][!d];
    if(ch[x][!d]) p[ch[x][!d]] = y;
    ch[x][!d] = y, p[y] = x, up(y), up(x);
  } // 1e3c2f
  void splay(int x){
    vi st{x};
    for(int y = x; !isRoot(y); y = p[y]) st.pb(p[y]);
    while(sz(st)) push(st.back()), st.pop_back();
    for(int y = p[x]; !isRoot(x); rotate(x), y = p[x])
      if(!isRoot(y)) rotate((ch[y][1] == x) == (ch[p[y]][1] == y) ? y : x);
  }
  int access(int x){ int last = 0;
    for(int y = x; y; last = y, y = p[y]) splay(y), ch[y][1] = last, up(y);
    splay(x); return last;
  }
  void makeRoot(int x){ access(x); swap(ch[x][0], ch[x][1]); rev[x] ^= 1; }
  int findRoot(int x){ access(x);
    while(ch[x][0]) push(x), x = ch[x][0];
    splay(x); return x;
  } // c13d88
  bool connected(int x, int y){ return findRoot(x) == findRoot(y); }
  void link(int x, int y){ makeRoot(x); p[x] = y; } // not connected
  void cut(int x, int y){ // edge x-y must exist
    makeRoot(x); access(y); ch[y][0] = p[x] = 0; up(y);
  }
  void update(int x, ll v){ access(x); val[x] = v; up(x); }
  ll query(int x, int y){ makeRoot(x); access(y); return sum[y]; }
  int lca(int r, int x, int y){ makeRoot(r); access(x); return access(y); }
}; // 8e491e
