/**
 * Author: someone on Codeforces
 * Date: 2017-03-14
 * Source: folklore
 * Description: Implicit treap. split(t, k) $\to$ (first k nodes, rest); merge(l, r)
 *  concatenates; ins(t, n, i) puts n at index i; each(t, f) visits in order in $O(n)$.
 * Usage: Node* t = 0; t = ins(t, new Node(x), i);
 * Time: O(\log N) expected
 * Status: stress-tested
 */
#pragma once

struct Node {
  Node *l = 0, *r = 0;
  int val, y, c = 1;
  Node(int val_) : val(val_){ static mt19937 rd; y = rd(); }
  void recalc();
};

int cnt(Node* n){ return n ? n->c : 0; }
void Node::recalc(){ c = cnt(l) + cnt(r) + 1; }

template<class Fn> void each(Node* n, Fn&& f){
  if(n){ each(n->l, f); f(n->val); each(n->r, f); }
} // 9feaaa

pair<Node*, Node*> split(Node* n, int k){
  if(!n) return {};
  if(cnt(n->l) >= k){ // "n->val >= k" for lower_bound(k)
    auto [L, R] = split(n->l, k);
    n->l = R;
    n->recalc();
    return {L, n};
  }else{
    auto [L, R] = split(n->r, k - cnt(n->l) - 1); // and just "k"
    n->r = L;
    n->recalc();
    return {n, R};
  }
} // e8be20

Node* merge(Node* l, Node* r){
  if(!l) return r;
  if(!r) return l;
  if(l->y > r->y){
    l->r = merge(l->r, r);
    return l->recalc(), l;
  }else{
    r->l = merge(l, r->l);
    return r->recalc(), r;
  }
} // 1594e3

Node* ins(Node* t, Node* n, int pos){
  auto [l, r] = split(t, pos);
  return merge(merge(l, n), r);
}

// Insert [l, r) before original k (k <= l or k >= r)
void move(Node*& t, int l, int r, int k){
  Node *a, *b, *c;
  tie(a, b) = split(t, l); tie(b, c) = split(b, r - l);
  if(k <= l) t = merge(ins(a, b, k), c);
  else t = merge(a, ins(c, b, k - r));
} // e8cbff
