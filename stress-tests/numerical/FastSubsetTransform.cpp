#include "../utilities/template.h"

#include "../../content/numerical/FastSubsetTransform.h"

int main(){
  rep(k,0,9){
    vi a(1<<k), b;
    for(int& x : a) x = rand();
    b = a; FST(b, false, INT_MAX);
    rep(i,0,sz(a)){
      ll z = 0;
      rep(j,0,sz(a)) if((i&j)==i) z += a[j];
      assert(b[i] == z%INT_MAX);
    }
    FST(b, true, INT_MAX);
    assert(a == b);
  }
  rep(k, 0, 10){
    vi a(1 << k), b = a, c = a, target = a;
    for(auto &x: a) x = rand() % 6 - 2;
    for(auto &x: b) x = rand() % 6 - 2;
    rep(i, 0, 1 << k) rep(j, 0, 1 << k) target[i & j] += a[i] * b[j];
    // rep(i, 0, 1 << k) cout << a[i] << ' '; cout << endl;
    // rep(i, 0, 1 << k) cout << b[i] << ' '; cout << endl;
    FST(a, false);
    FST(b, false);
    rep(i, 0, 1 << k) c[i] = a[i] * b[i];
    FST(c, true);
    // rep(i, 0, 1 << k) cout << c[i] << ' '; cout << endl;
    // rep(i, 0, 1 << k) cout << target[i] << ' '; cout << endl;
    assert(c == target);
  }
  const int mod = 998244353;
  rep(k, 0, 9){
    vi a(1 << k), b = a, target = a;
    for(int &x : a) x = rand() % mod;
    for(int &x : b) x = rand() % mod;
    rep(i, 0, 1 << k) rep(j, 0, 1 << k)
      target[i & j] = (int)((target[i & j] + (ll)a[i]*b[j]) % mod);
    assert(conv(a, b, mod) == target);
  }
  for(char op : {'&','|','^'}) for(int m : {0,1,2,15,998244353,INT_MAX}){
    if(op == '^' && m == 2) continue;
    rep(k,0,10){
      vi a(1<<k), b=a, want=a;
      for(auto v : {&a,&b}) for(int& x : *v) x = m ? rand()%m : rand()%9-4;
      rep(i,0,sz(a)) rep(j,0,sz(b)){
        int z = op=='&' ? i&j : op=='|' ? i|j : i^j;
        ll t = want[z]+(ll)a[i]*b[j];
        want[z] = m ? t%m : t;
      }
      assert(conv(a,b,m,op)==want);
    }
  }
  cout<<"Tests passed!"<<endl;
}
