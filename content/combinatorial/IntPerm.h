/**
 * Author: Simon Lindholm
 * Date: 2018-07-06
 * License: CC0
 * Description: Permutation of $0, \ldots, n-1$ to a unique integer in $[0, n!)$, not its lex rank; $n \le 20$ (ll).
 * Time: O(n)
 */
#pragma once

int permToInt(vi& v){
  int use = 0, i = 0, r = 0;
  for(int x:v) r = r * ++i + __builtin_popcount(use & -(1<<x)),
    use |= 1 << x;                     // (note: minus, not ~!)
  return r;
}
