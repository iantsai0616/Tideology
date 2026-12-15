/**
 * Author: Simon Lindholm
 * License: CC0
 * Source: http://codeforces.com/blog/entry/8219
 * Description: $a[i][j] = \min_{i < k < j}(a[i][k] + a[k][j]) + f(i, j)$: if $f(b, c) \le f(a, d)$
 *  and $f(a, c) + f(b, d) \le f(a, d) + f(b, c)$ for $a \le b \le c \le d$, then optimal
 *  $p[i][j-1] \le p[i][j] \le p[i+1][j]$; use leftmost ties, $p[i][i+1]=i+1$, cap $k$ at $j-1$.
 * Time: O(N^2)
 */
