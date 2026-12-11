/**
 * Author: Mattias de Zalenski, Fredrik Niemelä, Per Austrin, Simon Lindholm
 * Date: 2002-09-26
 * Source: Max Bennedich
 * Description: multinomial(v) $= (\sum v_i)! / \prod v_i!$, exact (no mod) while result $\cdot \sum v_i <$ 9e18.
 * Status: Tested on kattis:lexicography
 */
#pragma once

ll multinomial(vi& v){
  ll c = 1, m = v.empty() ? 1 : v[0];
  rep(i, 1, sz(v)) rep(j, 0, v[i]) c = c * ++m / (j+1);
  return c;
}
