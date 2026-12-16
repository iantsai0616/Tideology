#include "../utilities/template.h"

#include "../../content/data-structures/RMQ.h"

int main(){
  srand(2);
  rep(N, 0, 100){
    vi v(N);
    rep(i, 0, N) v[i] = i;
    random_shuffle(all(v));
    RMQ<int> rmq(v);
    rep(i, 0, N) rep(j, i+1, N+1){
      int m = rmq.query(i, j);
      int n = 1 << 29;
      rep(k, i, j) n = min(n, v[k]);
      assert(n == m);
    }
  }
  mt19937_64 rng(532);
  for(int n : {1,15,16,17,31,32,33,47,48,49,63,64,65,127,128,129,513}){
    rep(mode,0,4){
      vector<ll> a(n);
      rep(i,0,n) a[i] = mode==0 ? i : mode==1 ? -i : mode==2 ? 5 : (ll)(rng()%9);
      RMQ rmq(a);
      rep(l,0,n){
        ll best=LLONG_MAX;
        rep(r,l,n){
          best=min(best,a[r]);
          assert(rmq.query(l,r+1)==best);
        }
      }
    }
  }
  vector<ll> a(200000);
  for(auto& x:a) x=(ll)rng();
  RMQ rmq(a);
  rep(i,0,3000){
    int l=rng()%sz(a), r=l+1+rng()%(sz(a)-l);
    assert(rmq.query(l,r)==*min_element(a.begin()+l,a.begin()+r));
  }
  cout<<"Tests passed!"<<endl;
}
