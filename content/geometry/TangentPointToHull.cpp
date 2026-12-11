/**
 * Description: Tangents from p to strictly convex C: C is left of $p \to$ C[a] and right of $p \to$
 *  C[b]. Uses CycTsearch.
 * Usage: auto [a, b] = get_tangent(C, p); // indices
 * Time: O(\log N)
 */
/* The point should be strictly out of hull
  return arbitrary point on the tangent line */
pii get_tangent(vector<pll> &C, pll p) {
  auto gao = [&](int s) {
    return cyc_tsearch(sz(C), [&](int x, int y)
    { return ori(p, C[x], C[y]) == s; });
  };
  return pii(gao(1), gao(-1));
} // return (a, b), ori(p, C[a], C[b]) >= 0
