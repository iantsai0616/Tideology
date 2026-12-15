#include "../utilities/template.h"

#include "../../content/combinatorial/IntPerm.h"

int main(){
  int fact = 1;
  rep(n, 1, 11){
    fact *= n; vi p(n), seen(fact); iota(all(p), 0);
    do {
      int x = permToInt(p);
      assert(0 <= x && x < fact && !seen[x]++);
    }while(next_permutation(all(p)));
  }
  mt19937 rng(1);
  vi p(20); iota(all(p), 0); reverse(all(p));
  assert(permToInt(p) == 2432902008176639999LL);
  rep(it, 0, 10000){
    shuffle(all(p), rng);
    ll ans = 0;
    rep(i, 0, 20){
      ans *= i + 1;
      rep(j, 0, i) ans += p[j] > p[i];
    }
    assert(permToInt(p) == ans);
  }
  cout << "Tests passed!\n";
}
