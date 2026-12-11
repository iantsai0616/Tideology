/**
 * Description: prv, cur, nxt: consecutive vertices of a CCW polygon. Does the ray cur$\to$p start into the
 *  interior? strict = 1: along an edge is out, 0: in. btwangle: a$\to$p within angle b-a-c (CCW
 *  from b, $\le 180^\circ$; strict: not on the sides).
 */
// ori(a, b, c) >= 0, valid: "strict" angle from a-b to a-c
bool btwangle(pll a, pll b, pll c, pll p, int strict) {
  return ori(a, b, p) >= strict && ori(a, p, c) >= strict;
}
// whether vector{cur, p} in counter-clockwise order prv, cur, nxt
bool inside(pll prv, pll cur, pll nxt, pll p, int strict) {
  if (ori(cur, nxt, prv) >= 0)
    return btwangle(cur, nxt, prv, p, strict);
  return !btwangle(cur, prv, nxt, p, !strict);
}
