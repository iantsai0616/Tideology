#include "../utilities/template.h"
#include <bits/extc++.h>
#include "../../content/data-structures/OrderStatisticTree.h"

int main(){
  example();
  mt19937 rng(47);
  Tree<pii> t;
  vector<pii> a;
  rep(i, 0, 50000){
    int x = rng()%11;
    if(a.empty() || rng()%2){
      t.insert({x, i});
      a.insert(lower_bound(all(a), pii{x, i}), {x, i});
    }else{
      int j = rng()%sz(a);
      assert(t.erase(a[j]));
      a.erase(a.begin()+j);
    }
    assert(t.order_of_key({x, 0}) ==
      count_if(all(a), [&](pii p){return p.first < x;}));
    int k = rng()%(sz(a)+1);
    auto it = t.find_by_order(k);
    if(k == sz(a)) assert(it == t.end());
    else assert(*it == a[k]);
  }
  cout << "Tests passed!\n";
}
