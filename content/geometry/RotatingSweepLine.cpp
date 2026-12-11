/**
 * Description: Skeleton: rotates direction d through all p[j] - p[i] (distinct points), CCW starting from +x. At
 *  // do something: d = e[i].d, ord = indices sorted by cross(d, p) ascending (pos = inverse); points
 *  on a common line parallel to d are consecutive in ord and get reversed right after. Uses cmp.
 * Time: O(N^2 \log N)
 */
struct Event {
  pll d; int u, v;
  bool operator<(const Event &b) const {
    int ret = cmp(d, b.d, false);
    return ret == -1 ? false : ret; } // no tie-break
};
void rotatingSweepLine(const vector<pll> &p) {
  const int n = sz(p);
  vector<Event> e; e.reserve(n * (n - 1));
  for (int i = 0; i < n; i++)
    for (int j = 0; j < n; j++) // pos[i] < pos[j] when the event occurs
      if (i != j) e.pb({p[j] - p[i], i, j});
  sort(all(e));
  vector<int> ord(n), pos(n);
  iota(all(ord), 0);
  sort(all(ord), [&](int i, int j) { // initial order
      return p[i].Y != p[j].Y ? p[i].Y < p[j].Y : p[i].X < p[j].X; });
  for (int i = 0; i < n; i++) pos[ord[i]] = i;
  // initialize
  for (int i = 0, j = 0; i < sz(e); i = j) {
    // do something
    vector<pii> tmp;
    for (; j < sz(e) && !(e[i] < e[j]); j++)
      tmp.pb(pii(e[j].u, e[j].v));
    sort(all(tmp), [&](pii x, pii y){
        return pii(pos[x.F], pos[x.S]) < pii(pos[y.F], pos[y.S]); });
    for (auto [x, y] : tmp) // pos[x] + 1 == pos[y]
      tie(ord[pos[x]], ord[pos[y]], pos[x], pos[y]) = 
        make_tuple(ord[pos[y]], ord[pos[x]], pos[y], pos[x]);
  }
}
