/**
 * Author: Simon Lindholm
 * Date: 2016-03-22
 * License: CC0
 * Source: hacKIT, NWERC 2015
 * Description: pb\_ds set. find\_by\_order(k): iterator to k-th smallest
 *  (0-indexed, else end()); order\_of\_key(x): \#elements $< x$. Map: replace
 *  null\_type. Multiset: use (value, unique id), $id \ge 0$.
 * Usage: Tree<pii> t; t.insert({x, id}); t.erase({x, id});
 *  t.order_of_key({x, 0}); // count < x
 * Time: O(\log N)
 */
#pragma once

using namespace __gnu_pbds;

template<class T>
using Tree = tree<T, null_type, less<T>, rb_tree_tag,
    tree_order_statistics_node_update>;

void example(){
  Tree<int> t, t2; t.insert(8);
  auto it = t.insert(10).first;
  assert(it == t.lower_bound(9));
  assert(t.order_of_key(10) == 1);
  assert(t.order_of_key(11) == 2);
  assert(*t.find_by_order(0) == 8);
  t.join(t2); // assuming T < T2 or T > T2, merge t2 into t
}
