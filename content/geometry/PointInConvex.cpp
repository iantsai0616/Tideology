/**
 * Description: Is p inside strictly convex polygon C (CW or CCW, no collinear vertices)? strict = true (default):
 *  boundary is outside; false: boundary is inside. sz(C) $\le 2$: C is a point / segment.
 * Usage: PointInConvex(C, p, false); // boundary is inside
 * Time: O(\log N)
 */
bool PointInConvex(const vector<pll> &C, pll p, bool strict = true) {
  int a = 1, b = sz(C) - 1, r = !strict;
  if (sz(C) == 0) return false;
  if (sz(C) < 3) return r && btw(p, C[0], C.back());
  if (ori(C[0], C[a], C[b]) > 0) swap(a, b);
  if (ori(C[0], C[a], p) >= r || ori(C[0], C[b], p) <= -r)
    return false;
  while (abs(a - b) > 1) {
    int c = (a + b) / 2;
    (ori(C[0], C[c], p) > 0 ? b : a) = c;
  }
  return ori(C[a], C[b], p) < r;
}
