/**
 * Description: Area (not doubled) of the union of simple CCW pll polygons (may be non-convex, overlap, share edges
 *  or repeat).
 * Usage: ld a = polyUnion(polys); // vector<vector<pll>>
 * Time: O(E^2 \log E), E = total number of edges
 */
ld rat(pll a, pll b) {
  return sgn(b.X) ? (ld)a.X / b.X : (ld)a.Y / b.Y;
} // all poly. should be ccw
ld polyUnion(vector<vector<pll>> &poly) {
  ld res = 0;
  for (auto &p : poly)
    for (int a = 0; a < sz(p); ++a) {
      pll A = p[a], B = p[(a + 1) % sz(p)];
      vector<pair<ld, int>> segs = {{0, 0}, {1, 0}};
      for (auto &q : poly) {
        if (&p == &q) continue;
        for (int b = 0; b < sz(q); ++b) {
          pll C = q[b], D = q[(b + 1) % sz(q)];
          int sc = ori(A, B, C), sd = ori(A, B, D);
          if (sc != sd && min(sc, sd) < 0) {
            ld sa = cross(D - C, A - C), sb = cross(D - C, B - C);
            segs.pb({sa / (sa - sb), sgn(sc - sd)});
          }
          if (!sc && !sd && &q < &p && sgn(dot(B - A, D - C)) > 0) {
            segs.pb({rat(C - A, B - A), 1});
            segs.pb({rat(D - A, B - A), -1});
          }
        }
      } // 938023
      sort(all(segs));
      for (auto &s : segs) s.X = clamp(s.X, 0.0, 1.0);
      ld sum = 0;
      int cnt = segs[0].second;
      for (int j = 1; j < sz(segs); ++j) {
        if (!cnt) sum += segs[j].X - segs[j - 1].X;
        cnt += segs[j].Y;
      }
      res += cross(A, B) * sum;
    }
  return res / 2;
} // 2ab0c0
