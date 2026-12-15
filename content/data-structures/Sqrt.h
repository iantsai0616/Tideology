/**
 * Author: Tideology
 * Description: Sqrt decomposition skeleton, 1-based: elements 1..n, blocks 1..m,
 *  block b = [L(b), R(b)], id(i) = block of i. go(l, r, part, full): [l, r] clipped to
 *  [1, n] (empty = nothing); full(b) per whole block, part(b, x, y) per partly covered
 *  block, [x, y] = covered part. Keep data and tags in your own arrays; usual part:
 *  push(b) (apply tag to raw values), change a[x..y], build(b) (redo block summary).
 *  Common summaries are sorted values (count $< x$ = lower\_bound($x$ - tag)); for a tag K that only
 *  grows, min of $a_i - b_i K$ = lower hull of lines with a pointer, reset on build.
 * Usage: Sqrt s(n); s.go(l, r, [\&](int b, int x, int y){ ... }, [\&](int b){ ... });
 * Time: O(N/B + B) blocks/elements per go
 * Status: stress-tested
 */
#pragma once

struct Sqrt {
  int n, B, m;
  Sqrt(int n, int B_ = 0) : n(n),
    B(B_ ? B_ : max<int>(1, sqrt(n))), m(n/B + !!(n%B)){}
  int id(int i){ return (i - 1) / B + 1; }
  int L(int b){ return (b - 1) * B + 1; }
  int R(int b){ return b == m ? n : b * B; }
  template<class P, class Full>
  void go(int l, int r, P part, Full full){
    l = max<int>(l, 1), r = min(r, n);
    if(l > r) return;
    rep(b, id(l), id(r) + 1){
      int x = max(l, L(b)), y = min(r, R(b));
      if(x == L(b) && y == R(b)) full(b); else part(b, x, y);
    }
  }
}; // 1bb46e
