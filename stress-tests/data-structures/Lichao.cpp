#include "../utilities/template.h"
#include "../../content/data-structures/Lichao.h"

int main(){
  mt19937 rng(1); vector<ll> x(101); iota(all(x), -50);
  LiChao tr(x); vector<tuple<LF, ll, ll>> f;
  rep(it, 0, 10000){
    LF z{(int)rng()%200-100, (int)rng()%10000-5000};
    ll l=x[rng()%sz(x)], r=x[rng()%sz(x)]; if(l>r) swap(l, r);
    if(rng()%2) tr.add(z), l=x.front(), r=x.back(); else tr.add(z, l, r);
    f.pb({z, l, r});
    ll q=x[rng()%sz(x)], ans=4e18;
    for(auto [a, b, c]:f) if(b<=q and q<=c) ans=min(ans, a(q));
    assert(tr.query(q)==ans);
  }
  for(bool mn : {false, true}) for(int n : {1, 2, 3, 7, 8, 9, 63, 64, 65, 257}){
    vector<ll> xs;
    rep(i, 0, n) xs.pb(1LL*i*i-9);
    xs.pb(xs.back());
    LiChao t(xs, mn);
    vector<ll> best(n, mn ? t.INF : -t.INF);
    rep(i, 0, 1000){
      LF line{(int)(rng()%101)-50, (int)(rng()%100000)-50000};
      ll a = xs[rng()%n], b = xs[rng()%n];
      if(a>b) swap(a,b);
      if(i < n) a = b = xs[i];
      if(i >= n && i%7 == 0) t.add(line), a=xs[0], b=xs.back();
      else t.add(line, a, b);
      rep(j, 0, n){
        if(a<=xs[j] && xs[j]<=b)
          best[j] = mn ? min(best[j], line(xs[j])) : max(best[j], line(xs[j]));
        assert(t.query(xs[j]) == best[j]);
      }
    }
  }
  cout<<"Tests passed!\n";
}
