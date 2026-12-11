/**
 * Description: Exact angle order, CCW from +x axis. Same direction: shorter first, or -1 if same =
 *  false. No zero vectors.
 * Usage: sort(all(v), [](pll a, pll b){ return cmp(a, b); });
 * Time: O(1)
 */
// -1: a // b (if same), 0/1: a < b
int cmp(pll a, pll b, bool same = true){
#define is_neg(k) (sgn(k.Y) < 0 || (sgn(k.Y) == 0 && sgn(k.X) < 0))
  int A = is_neg(a), B = is_neg(b);
  if(A != B)
    return A < B;
  if(sgn(cross(a, b)) == 0)
    return same ? abs2(a) < abs2(b) : -1;
  return sgn(cross(a, b)) > 0;
}
