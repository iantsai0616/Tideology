/**
 * Author: Tideology
 * Description: Segment tree beats on [0, n): upd(l, r, ty, v) does $a_i = \min(a_i, v)$ (ty 0),
 *  $\max(a_i, v)$ (ty 1) or $a_i + v$ (ty 2) on [l, r); sum(l, r). A node keeps max, its count and
 *  the strict 2nd max; the min side is the same on $-a$. chmin stops where 2nd max $< v <$ max,
 *  changing only the max copies. All intermediates must fit ll; exclude LLONG\_MIN.
 * Usage: Beats t(a); t.upd(l, r, 0, v); t.sum(l, r);
 * Time: O(\log N) amortized for chmin/chmax only, $O(\log^2 N)$ with add
 * Status: stress-tested
 */
#pragma once

struct Beats {
  static constexpr ll NO = LLONG_MIN;
  struct S { ll m, m2, c; }; // max, strict 2nd max, count
  struct Nd { ll s, lz; S d[2]; }; // d[1] is on -a (the min)
  int n; vector<Nd> t;
  Beats(const vector<ll>& a) : n(sz(a)), t(2*bit_ceil(a.size())){
    if(n) build(a, 1, 0, n);
  }
  static S mg(S a, S b){
    if(a.m < b.m) swap(a, b);
    if(a.m > b.m) return {a.m, max(a.m2, b.m), a.c};
    return {a.m, max(a.m2, b.m2), a.c + b.c};
  }
  void pull(int x){
    Nd &a = t[2*x], &b = t[2*x+1];
    t[x] = {a.s+b.s, 0, {mg(a.d[0],b.d[0]), mg(a.d[1],b.d[1])}};
  }
  void build(const vector<ll>& a, int x, int l, int r){
    if(r - l == 1)
      return void(t[x] = {a[l], 0, {{a[l],NO,1},{-a[l],NO,1}}});
    int m = (l + r) / 2;
    build(a, 2*x, l, m), build(a, 2*x+1, m, r), pull(x);
  } // e2d611
  void add(int x, int len, ll v){
    Nd& o = t[x]; o.s += v * len, o.lz += v;
    rep(k, 0, 2){
      S& d = o.d[k]; d.m += k ? -v : v;
      if(d.m2 != NO) d.m2 += k ? -v : v;
    }
  }
  void cap(int x, int k, ll w){ // side k: m = min(m, w)
    Nd& o = t[x]; S &d = o.d[k], &e = o.d[!k];
    if(d.m <= w) return;
    o.s += (k ? 1 : -1) * (d.m - w) * d.c;
    if(e.m == -d.m) e.m = -w; else if(e.m2 == -d.m) e.m2 = -w;
    d.m = w;
  }
  void push(int x, int l, int m, int r){
    Nd& o = t[x];
    if(o.lz) add(2*x, m-l, o.lz), add(2*x+1, r-m, o.lz), o.lz=0;
    for(int c : {2*x, 2*x+1}) rep(k, 0, 2) cap(c, k, o.d[k].m);
  } // b0f53d
  void upd(int L, int R, int ty, ll v,
           int x = 1, int l = 0, int r = -1){
    if(r < 0) r = n;
    ll w = ty ? -v : v;
    if(R <= l || r <= L || (ty < 2 && t[x].d[ty].m <= w)) return;
    if(L <= l && r <= R){
      if(ty == 2) return add(x, r - l, v);
      if(t[x].d[ty].m2 < w) return cap(x, ty, w);
    }
    int m=(l+r)/2; push(x,l,m,r), upd(L, R, ty, v, 2*x, l, m);
    upd(L, R, ty, v, 2*x+1, m, r), pull(x);
  }
  ll sum(int L, int R, int x = 1, int l = 0, int r = -1){
    if(r < 0) r = n;
    if(R <= l || r <= L) return 0;
    if(L <= l && r <= R) return t[x].s;
    int m = (l + r) / 2; push(x, l, m, r);
    return sum(L, R, 2*x, l, m) + sum(L, R, 2*x+1, m, r);
  }
}; // 39d029
