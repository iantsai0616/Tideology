/**
 * Author: Simon Lindholm
 * License: CC0
 * Source: http://codeforces.com/blog/entry/8219
 * Description: For $a[i][j] = \min_{i < k < j}(a[i][k] + a[k][j]) + f(i, j)$: if
 *  $f(b, c) \le f(a, d)$ and $f(a, c) + f(b, d) \le f(a, d) + f(b, c)$ for all
 *  $a \le b \le c \le d$, the optimal $p[i][j]$ obeys $p[i][j-1] \le p[i][j] \le p[i+1][j]$;
 *  iterate by increasing length, scanning only that range.
 * Time: O(N^2)
 */
