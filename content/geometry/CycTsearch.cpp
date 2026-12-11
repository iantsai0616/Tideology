/**
 * Description: Argmax over a cyclically unimodal sequence, e.g. cross(d, C[i]) on strictly convex
 *  C. pred(a, b) = a is strictly better than b.
 * Usage: cyc_tsearch(n, [\&](int a, int b){return f(a)>f(b);})
 * Time: O(\log N)
 */
int cyc_tsearch(int n, auto pred) {
  if (n == 1) return 0;
  int l = 0, r = n; bool rv = pred(1, 0);
  while (r - l > 1) {
    int m = (l + r) / 2;
    if (pred(0, m) ? rv: pred(m, (m + 1) % n)) r = m;
    else l = m;
  }
  return pred(l, r % n) ? l : r % n;
}
