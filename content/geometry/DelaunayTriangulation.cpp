/**
 * Author: Philippe Legault
 * Date: 2016
 * License: MIT
 * Source: https://github.com/Bathlamos/delaunay-triangulation/, KACTL FastDelaunay
 * Description: Delaunay triangulation of points ($|x| \le 10^9$), returned as points (not indices):
 *  triangle i = t[3i], t[3i+1], t[3i+2], each CCW. All collinear: empty.
 * Usage: vector<pll> t = triangulate(pts);
 * Time: O(N \log N)
 * Status: stress-tested against brute force
 */
typedef struct Quad* Q;
typedef __int128 lll;
pll arb(LLONG_MAX, LLONG_MAX); // not equal to any point
ll cr(pll p, pll a, pll b){ return cross(a - p, b - p); }
struct Quad {
  Q rot, o; pll p = arb; bool mark;
  pll& F(){ return r()->p; } Q& r(){ return rot->rot; }
  Q prev(){return rot->o->rot;} Q next(){return r()->prev();}
} *H;
bool circ(pll p, pll a, pll b, pll c){ // p in circumcircle?
  lll p2 = abs2(p), A = abs2(a) - p2,
    B = abs2(b) - p2, C = abs2(c) - p2;
  return cr(p, a, b)*C + cr(p, b, c)*A + cr(p, c, a)*B > 0;
} // 43cdd4
deque<array<Quad, 4>> pool;
Q makeEdge(pll orig, pll dest){
  Q r = H;
  if(H) H = H->o;
  else {
    r = pool.emplace_back().data();
    rep(i,0,4) r[i].rot = r + (i+1)%4;
  }
  rep(i,0,4) r = r->rot, r->p = arb, r->o = i&1 ? r : r->r();
  r->p = orig; r->F() = dest; return r;
}
void splice(Q a, Q b){
  swap(a->o->rot->o, b->o->rot->o); swap(a->o, b->o); }
Q connect(Q a, Q b){
  Q q = makeEdge(a->F(), b->p);
  splice(q, a->next()); splice(q->r(), b); return q;
} // ec3513
pair<Q, Q> rec(const vector<pll>& s){
  if(sz(s) <= 3){
    Q a = makeEdge(s[0], s[1]);
    if(sz(s) == 2) return {a, a->r()};
    Q b = makeEdge(s[1], s[2]); splice(a->r(), b);
    ll side = cr(s[0], s[1], s[2]);
    Q c = side ? connect(b, a) : 0;
    return {side < 0 ? c->r() : a, side < 0 ? c : b->r()};
  }
#define H(e) e->F(), e->p
#define valid(e) (cr(e->F(), H(base)) > 0)
  Q A, B, ra, rb; int half = sz(s) / 2;
  tie(ra, A) = rec({s.begin(), s.end() - half});
  tie(B, rb) = rec({s.end() - half, s.end()});
  while((cr(B->p, H(A)) < 0 && (A = A->next())) ||
        (cr(A->p, H(B)) > 0 && (B = B->r()->o)));
  Q base = connect(B->r(), A); // a87a00
  if(A->p==ra->p) ra = base->r(); if(B->p==rb->p) rb = base;
#define DEL(e, init, dir) Q e = init->dir; if(valid(e)) \
    while(circ(e->dir->F(), H(base), e->F())){ \
      Q t = e->dir; \
      splice(e, e->prev()); splice(e->r(), e->r()->prev()); \
      e->o = H; H = e; e = t; \
    }
  for(;;){
    DEL(LC, base->r(), o); DEL(RC, base, prev());
    if(!valid(LC) && !valid(RC)) break;
    if(!valid(LC) || (valid(RC) && circ(H(RC), H(LC))))
      base = connect(RC, base->r());
    else base = connect(base->r(), LC->r());
  }
  return {ra, rb};
} // 1b3516
#undef H
#undef valid
#undef DEL
vector<pll> triangulate(vector<pll> pts){
  H = 0; pool.clear(); sort(all(pts));
  pts.erase(unique(all(pts)), pts.end());
  if(sz(pts) < 2) return {};
  Q e = rec(pts).first;
  vector<Q> q = {e}; int qi = 0;
  while(cr(e->o->F(), e->F(), e->p) < 0) e = e->o;
#define ADD { Q c = e; do { c->mark = 1; pts.pb(c->p); \
  q.pb(c->r()); c = c->next(); } while(c != e); }
  ADD; pts.clear();
  while(qi < sz(q)) if(!(e = q[qi++])->mark) ADD;
  return pts;
} // 0318b4
#undef ADD
