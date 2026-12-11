/**
 * Description: Intersection points of circles a, b. Returns false if they do not meet or have the same center.
 *  p1 is left of $a.O \to b.O$, p2 is right; tangent: p1 = p2.
 */
bool CCinter(Cir a, Cir b, pdd &p1, pdd &p2) {
  pdd o1 = a.O, o2 = b.O;
  double r1 = a.R, r2 = b.R, d2 = abs2(o1 - o2), d = sqrt(d2);
  if(!sgn(d) || d < abs(r1 - r2) || d > r1 + r2) return 0;
  pdd u = (o1 + o2) * 0.5 + (o1 - o2) * ((r2 * r2 - r1 * r1) / (2 * d2));
  double A = sqrt((r1 + r2 + d) * (r1 - r2 + d) * (r1 + r2 - d) * (-r1 + r2 + d));
  pdd v = pdd(o1.Y - o2.Y, -o1.X + o2.X) * A / (2 * d2);
  p1 = u + v, p2 = u - v;
  return 1;
}
