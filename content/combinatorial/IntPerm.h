/**
 * Author: Simon Lindholm
 * Date: 2018-07-06
 * License: CC0
 * Description: Bijection: permutations of $0..n-1$ $\to [0, n!)$, not lex rank; $n \le 20$.
 * Time: O(n)
 */
#pragma once

ll permToInt(const vi& v){
  int use = 0, i = 0; ll r = 0;
  for(int x:v) r = r * ++i + __builtin_popcount(use & -(1<<x)),
    use |= 1 << x;                     // (note: minus, not ~!)
  return r;
}
