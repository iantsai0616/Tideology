#include "../utilities/template.h"
#include "../../content/data-structures/SegTreeBeats.h"

int main(){
  mt19937 rng(11);
  rep(it, 0, 4000){
    int n = rng()%21, R = rng()%2 ? 5 : 1000000000;
    vector<ll> a(n); for(ll& v : a) v = (ll)(rng()%(2*R+1)) - R;
    Beats t(a);
    rep(q, 0, 300){
      int l = rng()%(n+1), r = rng()%(n+1); if(l > r) swap(l, r);
      int ty = rng()%4; ll v = (ll)(rng()%(2*R+1)) - R;
      if(ty == 3){ ll s = 0; rep(i, l, r) s += a[i]; assert(t.sum(l, r) == s); continue; }
      if(ty == 2) v /= 8;
      t.upd(l, r, ty, v);
      rep(i, l, r) a[i] = ty == 0 ? min(a[i], v) : ty == 1 ? max(a[i], v) : a[i] + v;
    }
    rep(i, 0, n) assert(t.sum(i, i+1) == a[i]);
  }
  for(int n : {31,32,33,127,128,129,511,512,513}){
    vector<ll> a(n);
    Beats t(a);
    rep(i, 0, 5000){
      int l=rng()%n, r=l+1+rng()%(n-l), op=rng()%3;
      ll x=(int)(rng()%101)-50;
      t.upd(l,r,op,x);
      rep(j,l,r) a[j]=op==0 ? min(a[j],x) : op==1 ? max(a[j],x) : a[j]+x;
      assert(t.sum(l,r)==accumulate(a.begin()+l,a.begin()+r,0LL));
    }
    rep(i,0,n) assert(t.sum(i,i+1)==a[i]);
  }
  cout << "Tests passed!\n";
}
