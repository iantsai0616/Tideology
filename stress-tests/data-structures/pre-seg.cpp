#include "../utilities/template.h"
#include "../../content/data-structures/pre-seg.h"

int main(){
  mt19937 rng(1); int n=100; Seg st(n, 10000); vi root{0}; vector<vi> a(1, vi(n));
  size_t cap = st.t.capacity();
  rep(it, 0, 10000){
    int old=rng()%sz(root), p=rng()%n, x=rng()%100000;
    root.pb(st.modify(root[old], p, x)); a.pb(a[old]); a.back()[p]=x;
    assert(st.t.capacity() == cap);
    int ver=rng()%sz(root), l=rng()%n, r=rng()%n; if(l>r) swap(l, r); ++r;
    assert(st.query(root[ver], l, r)==accumulate(a[ver].begin()+l, a[ver].begin()+r, 0LL));
  }
  // Branch from old versions without reserve, including vector reallocations.
  for(int len : {1, 2, 3, 31, 32, 33, 97}){
    Seg tree(len);
    vi roots{0};
    vector<vector<ll>> versions(1, vector<ll>(len));
    rep(i, 0, 3000){
      int old = rng()%sz(roots), pos = rng()%len;
      ll val = (ll)rng() * 10 - 20000000000LL;
      roots.pb(tree.modify(roots[old], pos, val));
      versions.pb(versions[old]);
      versions.back()[pos] = val;
      for(int v : {old, sz(roots)-1, (int)(rng()%sz(roots))}){
        int l = rng()%(len+1), r = rng()%(len+1);
        if(l > r) swap(l, r);
        auto it = versions[v].begin();
        assert(tree.query(roots[v], l, r) == accumulate(it+l, it+r, 0LL));
        assert(tree.query(roots[v], pos, pos+1) == versions[v][pos]);
      }
    }
  }
  for(int n : {1, 2, 3, 7, 8, 9, 31, 32, 33, 257}){
    Seg st(n);
    vi root{0}, cnt(n), a(500);
    for(int& x : a){
      x = rng()%n;
      root.pb(st.modify(root.back(), x, ++cnt[x]));
    }
    rep(it, 0, 1500){
      int l = rng()%sz(a), r = l+1+rng()%(sz(a)-l);
      vi v(a.begin()+l, a.begin()+r);
      sort(all(v));
      for(int k : {1, r-l, 1+(int)(rng()%(r-l))})
        assert(st.kth(root[l], root[r], k) == v[k-1]);
    }
  }
  Seg big(3);
  int v = big.modify(0, 0, 1LL<<40);
  v = big.modify(v, 2, 1);
  assert(big.kth(0, v, 1LL<<40) == 0);
  assert(big.kth(0, v, (1LL<<40)+1) == 2);
  cout<<"Tests passed!\n";
}
