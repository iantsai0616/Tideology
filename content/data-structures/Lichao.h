/**
 * Description: Min of lines $mx+b$ (mn = false: max) at fixed x-coords xs. add(f, l, r): f
 *  only on $l \le x \le r$. query(x): x in xs; $\pm$4e18 if uncovered.
 * Usage: LiChao tr(xs); tr.add({m, b}); tr.query(x);
 * Time: O(\log N) per line/query, O(\log^2 N) per segment
 * Status: stress-tested
 */
#pragma once

struct LF {
  ll m=0, b=0;
  ll operator()(ll x) const { return m*x+b; }
};
struct LiChao {
  const ll INF = 4e18;
  vector<ll> x; vector<LF> st; bool mn;
  LiChao(vector<ll> x_, bool mn_=true) : x(move(x_)), mn(mn_){
    sort(all(x)); x.erase(unique(all(x)), x.end());
    assert(sz(x));
    st.assign(2*bit_ceil(x.size()), {0, mn?INF:-INF});
  } // 0bcefe
  bool cmp(LF a, LF b, int p){
    ll u=a(x[p]), v=b(x[p]); return mn ? u<v : u>v; }
  void add(LF f, int l, int r, int p){
    int m=(l+r)/2; if(cmp(f,st[p],m)) swap(f,st[p]);
    if(r-l==1) return;
    if(cmp(f,st[p],l)) add(f, l, m, p*2);
    else if(cmp(f,st[p],r-1)) add(f, m, r, p*2+1);
  }
  void add(LF f){ add(f, 0, sz(x), 1); }
  void add(LF f, int a, int b, int l, int r, int p){
    if(b<=l or r<=a) return;
    if(a<=l and r<=b) return add(f, l, r, p);
    int m=(l+r)/2;
    add(f, a, b, l, m, p*2); add(f, a, b, m, r, p*2+1);
  } // 1f13b0
  void add(LF f, ll l, ll r){ // x in [l, r]
    int a=lower_bound(all(x), l)-x.begin();
    int b=upper_bound(all(x), r)-x.begin();
    if(a<b) add(f, a, b, 0, sz(x), 1); }
  ll query(int p, int l, int r, int q){
    ll ans=st[p](x[q]);
    if(r-l==1) return ans;
    int m=(l+r)/2; ll z=q<m?query(2*p,l,m,q):query(2*p+1,m,r,q);
    return mn?min(ans, z):max(ans, z);
  }
  ll query(ll q){
    int i=lower_bound(all(x), q)-x.begin();
    return assert(x.at(i)==q), query(1, 0, sz(x), i);
  }
}; // 77e6df
