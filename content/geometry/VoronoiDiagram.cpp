/**
 * Description: vec[u]: bisectors of u's Delaunay edges as Lines with pts[u] on the left; halfPlaneInter(vec[u]
 *  + box) = cell of u. Needs Delaunay; points distinct, not all collinear.
 * Usage: build_voronoi_line(n, pts); // pts *= 2 first; then |x| <= 1e9
 * Time: O(N \log N) for the lines
 */
vector<vector<Line>> vec;
void build_voronoi_line(int n, vector<pll> &pts) {
  vector<pll> t = triangulate(pts); map<pll, int> id;
  rep(i, 0, n) id[pts[i]] = i; vec.assign(n, {});
  rep(i, 0, sz(t)) {
    pll a = t[i], b = t[i / 3 * 3 + (i + 1) % 3];
    for (auto [u, v] : {pair(a, b), pair(b, a)}) {
      pll m = (u + v) / 2LL, d = perp(v - u) / 2LL;
      vec[id[u]].pb(Line(m, m + d));
    }
  }
}
