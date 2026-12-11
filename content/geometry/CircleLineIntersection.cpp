/**
 * Description: Circle (c, r) $\cap$ infinite line ab ($a \ne b$; not a segment): 0, 1 (tangent) or 2 points,
 *  in order along $a \to b$.
 * Time: O(1)
 */
vector<pdd> circleLineIntersection(pdd c, double r, pdd a, pdd b) {
  pdd p = a + (b - a) * dot(c - a, b - a) / abs2(b - a);
  double s = cross(b - a, c - a), h2 = r * r - s * s / abs2(b - a);
  if (sgn(h2) < 0) return {};
  if (sgn(h2) == 0) return {p};
  pdd h = (b - a) / abs(b - a) * sqrt(h2);
  return {p - h, p + h};
}
