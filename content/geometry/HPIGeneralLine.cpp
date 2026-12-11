/**
 * Description: Lines $ax+by+c \le 0$ (LN(S, T): left of $S \to T$). In halfPlaneInter use LN as
 *  Line, x.dir() for x.Y - x.X, sort by cmp(a, b). $|a|, |b| \le 10^9$.
 * Time: O(1) per operation
 */
// replace corresponding functions in vector HPI
using i128 = __int128;
int sgn(i128 v){ return (v > 0) - (v < 0); }
struct LN {
  ll a, b, c; // ax + by + c <= 0
  pll dir() const { return pll(a, b); }
  LN(ll ta, ll tb, ll tc) : a(ta), b(tb), c(tc) {}
  LN(pll S, pll T): a((T-S).Y), b(-(T-S).X), c(cross(T,S)) {}
};
pdd intersect(LN A, LN B) {
  double c = cross(A.dir(), B.dir());
  i128 a = i128(A.c) * B.a - i128(B.c) * A.a;
  i128 b = i128(A.c) * B.b - i128(B.c) * A.b;
  return pdd(-b / c, a / c);
}
bool isin(LN l, LN A, LN B) {
  i128 c = cross(A.dir(), B.dir());
  i128 a = i128(A.c) * B.a - i128(B.c) * A.a;
  i128 b = i128(A.c) * B.b - i128(B.c) * A.b;
  return sgn(a * l.b - b * l.a + c * l.c) * sgn(c) < 0;
}
int cmp(LN a, LN b) {
  if (int c = cmp(a.dir(), b.dir(), false); c != -1) return c;
  return i128(abs(b.a) + abs(b.b)) * a.c > i128(abs(a.a) + abs(a.b)) * b.c;
}
