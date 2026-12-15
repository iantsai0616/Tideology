#include "../utilities/template.h"
#include "../../content/numerical/Operation.h"

Poly naive(const Poly& a, const Poly& b, int n){
  Poly c(n);
  rep(i,0,sz(a)) rep(j,0,min(sz(b),n-i))
    c[i+j]=(c[i+j]+a[i]*b[j])%mod;
  return c;
}
ll at(const Poly& a,ll x){
  ll r=0;
  for(int i=sz(a);i--;) r=(r*x+a[i])%mod;
  return r;
}
ll fac[513], facp[513];
int main(){
  fac[0] = 1;
  rep(i,1,513) fac[i] = mul(i, fac[i-1]);
  rep(i,0,513) facp[i] = Pow(fac[i], mod-2);
  assert(TaylorShift({}, 1).empty());
  mt19937 rng(1);
  assert(Mul({},{}).empty() && Mul({1,2},{}).empty());
  assert(Sqrt({3})==Poly{-1} && Sqrt({0,1})==Poly{-1});
  assert(PolyPow({0,1},LLONG_MAX)==Poly(2));
  assert(Evaluate({}, {0,1})==Poly(2));
  assert(Interpolate({},{}).empty());
  rep(it,0,2000){
    int n=it<3 ? 513 : rng()%80+1, m=rng()%n+1;
    Poly a(n),b(m),x(n),y(n);
    for(ll& z:a) z=rng()%mod;
    for(ll& z:b) z=rng()%mod;
    assert(Mul(a,b)==naive(a,b,n+m-1));
    if(!b.back()) b.back()=1;
    auto [q,r]=Divide(a,b);
    Poly got=naive(q,b,n);
    assert(sz(r)<m);
    rep(i,0,sz(r)) got[i]=add(got[i],r[i]);
    assert(got==a);
    iota(all(x),0); shuffle(all(x),rng);
    rep(i,0,n) y[i]=at(a,x[i]);
    assert(Evaluate(a,x)==y && Interpolate(x,y)==a);
    x.resize(m); y.resize(m);
    assert(Evaluate(a,x)==y);
    ll c=rng()%mod;
    Poly shift=TaylorShift(a,c);
    for(ll z:x) assert(at(shift,z)==at(a,add(z,c)));
    a[0]=1;
    Poly one(n); one[0]=1;
    assert(naive(a,Inverse(a),n)==one);
    a[0]=0;
    Poly e=Exp(a);
    assert(e[0]==1 && Ln(e)==a);
    rep(i,1,n){
      ll s=0;
      rep(j,1,i+1) s=add(s,mul(j,mul(a[j],e[i-j])));
      assert(mul(i,e[i])==s);
    }
    if(it%3) a[0]=rng()%mod;
    if(it%5==0) fill_n(a.begin(),m,0);
    int k=rng()%6;
    rep(i,0,k) one=naive(one,a,n);
    assert(PolyPow(a,k)==one);
    Poly sq=naive(a,a,n), root=Sqrt(sq);
    assert(sz(root)==n && naive(root,root,n)==sq);
  }
  cout<<"Tests passed!\n";
}
