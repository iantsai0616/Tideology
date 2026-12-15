/**
 * Author: Unknown
 * Date: 2002-09-15
 * Source: predates tinyKACTL
 * Description: For $a,b\ge0$, returns $g = \gcd(a, b)$ and sets $ax + by = g$. If $g = 1$, x is $a^{-1} \bmod b$ but may be
 *  negative: use $(x \% b + b) \% b$. For gcd alone use \texttt{\_\_gcd}.
 * Time: O(\log \min(a, b))
 */
#pragma once

ll euclid(ll a, ll b, ll &x, ll &y){
  if(!b) return x = 1, y = 0, a;
  ll d = euclid(b, a % b, y, x);
  return y -= a/b * x, d;
}
