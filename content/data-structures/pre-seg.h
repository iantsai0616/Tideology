/**
 * Description: Persistent segment tree on [0, n): point assign, sum of [l, r). modify
 *  returns a new root, old roots stay valid; root 0 = all zeros.
 * Usage: Seg st(n, q); // reserve for q updates
 *  int v = st.modify(0, p, x); st.query(v, l, r);
 * Time: O(\log n) per operation
 * Status: stress-tested
 */
#pragma once

struct Seg {
  struct Node { int32_t ch[2]{}; ll val=0; };
  vector<Node> t{{}};
  int n;
  Seg(int n_, size_t q = 0) : n(n_){
    t.reserve(1 + q * (n > 1 ? __lg(n-1)+2 : 1));
  }
  int modify(int u, int l, int r, int p, ll x){
    int v = sz(t); t.pb(t[u]);
    if(r-l == 1) return t[v].val=x, v;
    int m=l+(r-l)/2, d=p>=m;
    if(d) t[v].ch[1]=modify(t[v].ch[1], m, r, p, x);
    else t[v].ch[0]=modify(t[v].ch[0], l, m, p, x);
    t[v].val=t[t[v].ch[0]].val+t[t[v].ch[1]].val;
    return v;
  }
  int modify(int root, int p, ll x){
    assert(0<=p and p<n); return modify(root, 0, n, p, x);
  }
  ll query(int u, int l, int r, int a, int b) const {
    if(!u or b<=l or r<=a) return 0;
    if(a<=l and r<=b) return t[u].val;
    int m=l+(r-l)/2; auto c=t[u].ch;
    return query(c[0], l, m, a, b)+query(c[1], m, r, a, b);
  }
  ll query(int root, int l, int r) const {
    return query(root, 0, n, l, r);
  }
};
