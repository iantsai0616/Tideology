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

namespace ds = __gnu_pbds;
template<class T>
using Tree = ds::tree<T, ds::null_type, less<T>,
    ds::rb_tree_tag, ds::tree_order_statistics_node_update>;
