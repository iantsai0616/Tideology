/**
 * Description: Triangles (a, b, c), CCW seen from outside, as indices into hull.P (= input with a few swaps). A
 *  flat face may be several triangles (polygon\_face\_num merges). All coplanar: res is empty.
 * Usage: convex_hull_3D hull(pts); for (auto f : hull.res) ...
 * Time: O(N^2), $N^2$ bytes of memory
 */
struct convex_hull_3D {
struct Face {
  int a, b, c;
  Face(int ta, int tb, int tc): a(ta), b(tb), c(tc) {}
}; // return the faces with pt indexes
vector<Face> res;
vector<Point> P;
convex_hull_3D(const vector<Point> &_P): res(), P(_P) {
  int n = sz(P), j;
  rep(k, 1, 4) { // make P[0..3] non-coplanar
    for (j = k; j < n; j++) if (sgn(k < 2 ? abs2(P[0] - P[j])
      : k < 3 ? abs2(cross3(P[j], P[0], P[1]))
      : volume(P[0], P[1], P[2], P[j]))) break;
    if (j >= n) return; else swap(P[k], P[j]);
  } // 53f5fa
  vector<string> flag(n, string(n, 0));
  res.emplace_back(0, 1, 2); res.emplace_back(2, 1, 0);
  for (int i = 3; i < n; ++i) {
    vector<Face> next;
    for (auto f : res) {
      int d = sgn(volume(P[f.a], P[f.b], P[f.c], P[i]));
      if (d <= 0) next.pb(f);
      bool ff = d > 0;
      flag[f.a][f.b] = flag[f.b][f.c] = flag[f.c][f.a] = ff;
    }
    for (auto f : res) {
      auto F = [&](int x, int y) {
        if (flag[x][y] > 0 && flag[y][x] <= 0)
          next.emplace_back(x, y, i);
      };
      F(f.a, f.b); F(f.b, f.c); F(f.c, f.a);
    }
    res.swap(next);
  }
} // 25af0b
bool same(Face s, Face t) {
  if (sgn(volume(P[s.a], P[s.b], P[s.c], P[t.a])) != 0) return 0;
  if (sgn(volume(P[s.a], P[s.b], P[s.c], P[t.b])) != 0) return 0;
  if (sgn(volume(P[s.a], P[s.b], P[s.c], P[t.c])) != 0) return 0;
  return 1;
}
int polygon_face_num() {
  int ans = 0;
  rep(i, 0, sz(res)) ans += none_of(res.begin(), res.begin()+i,
    [&](Face g) { return same(res[i], g); });
  return ans;
}
double get_volume() {
  double ans = 0;
  for (auto f : res)
    ans += volume(Point(0, 0, 0), P[f.a], P[f.b], P[f.c]);
  return fabs(ans / 6);
} // ff1ce3
double get_dis(Point p, Face f) {
  Point p1 = P[f.a], p2 = P[f.b], p3 = P[f.c];
  return fabs(volume(p1,p2,p3,p)) / area(p1,p2,p3);
}
}; // c78363
