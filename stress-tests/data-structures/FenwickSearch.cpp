#include "../utilities/template.h"
#include "../../content/data-structures/FenwickSearch.h"

int main(){
  mt19937 rng(2);
  rep(z, 0, 3000){
    int n = rng() % 41; BIT b(n); vector<ll> a(n);
    rep(i, 0, n) if(rng() % 2) a[i] = rng() % 6, b.add(i, a[i]);
    rep(q, 0, 30){
      ll k = rng() % 121; int want = 0; ll s = 0;
      while(want < n && s + a[want] < k) s += a[want], want++;
      assert(b.lower_bound(k) == want);
      int r = rng() % (n + 1); assert(b.sum(r) == accumulate(a.begin(), a.begin() + r, 0LL));
    }
  }
  cout << "Tests passed!\n";
}
