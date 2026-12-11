/**
 * Description: Snippet (n distinct pts, cmp) for DP over strictly convex polygons. solve(b): polygons with lowest
 *  vertex b; edges $i \to j$ come by angle CCW from +x, so a CCW polygon is a chain in that order;
 *  parallel ties never chain collinear points.
 * Time: O(N^3)
 */
sort(all(pts), [&](pll x, pll y) {
  return x.Y != y.Y ? x.Y < y.Y : x.X < y.X;
});
auto getvec = [&](pii x) { return pts[x.S] - pts[x.F]; };
vector<pii> trans;
for (int j = 0; j < n; j++)
  for (int k = 0; k < n; k++)
    if (j != k) trans.pb(pii(j, k));
sort(all(trans), [&](pii x, pii y) -> bool{
  int tmp = cmp(getvec(x), getvec(y), false);
  if (tmp != -1) return tmp;
  pll v = getvec(x);
  return dot(v, pts[x.F]) > dot(v, pts[y.F]);
});
// DP for convex hull vertices (no points on edges)
auto solve = [&](int bottom) { // O(n^3)
  // vector<ll> dp(n);
  for (int j = bottom + 1; j < n; j++) {
    // check whether bottom -> j is legal
    // init trans -> j
  }
  for (auto [i, j] : trans) {
    if (i <= bottom || j <= bottom ||
        ori(pts[bottom], pts[i], pts[j]) <= 0) continue;
    // check whether i -> j is legal
    // normal trans i -> j
  }
  for (int j = bottom + 1; j < n; j++) {
    // check whether j -> bottom is legal
    // end trans j ->
  }
};
for(int i = 0; i < n; i++) solve(i);
