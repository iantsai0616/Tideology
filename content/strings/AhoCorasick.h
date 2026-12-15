/**
 * Author: Simon Lindholm
 * Date: 2015-02-18
 * License: CC0
 * Source: marian's (TC) code
 * Description: Patterns over chars [first, first+alpha) (enum, default 'A'..'Z'),
 *  non-empty, duplicates ok. find(w)[i] = index of the longest pattern ending at w[i],
 *  or -1. findAll(pat, w)[i] = all patterns starting at w[i], shortest first. To count
 *  all matches, use nmatches (comments in find).
 * Usage: AhoCorasick ac(pat); vi r = ac.find(w);
 * Time: O(26N) build, N = total pattern length; O(|w|) find
 * Status: stress-tested
 */
#pragma once

struct AhoCorasick {
  enum {alpha = 26, first = 'A'}; // change this!
  struct Node {
    // (nmatches is optional)
    int back = 0, start = -1, end = -1, nmatches = 0;
    signed next[alpha]; // not ll: memory
    Node(int v){ memset(next, v, sizeof(next)); }
  };
  vector<Node> N;
  vi backp;
  void insert(const string& s, int j){
    assert(!s.empty());
    int n = 0;
    for(char c : s){
      signed& m = N[n].next[c - first];
      if(m == -1){ n = m = sz(N); N.emplace_back(-1); }
      else n = m;
    }
    if(N[n].end == -1) N[n].start = j;
    backp.pb(N[n].end);
    N[n].end = j;
    N[n].nmatches++;
  } // 3e1b06
  AhoCorasick(const vector<string>& pat) : N(1, -1){
    rep(i, 0, sz(pat)) insert(pat[i], i);
    N[0].back = sz(N);
    N.emplace_back(0);

    queue<int> q;
    for(q.push(0); !q.empty(); q.pop()){
      int n = q.front(), prev = N[n].back;
      rep(i, 0, alpha){
        signed &ed = N[n].next[i], y = N[prev].next[i];
        if(ed == -1) ed = y;
        else {
          N[ed].back = y;
          (N[ed].end == -1 ? N[ed].end : backp[N[ed].start])
            = N[y].end;
          N[ed].nmatches += N[y].nmatches;
          q.push(ed);
        }
      }
    }
  } // 00dbb1
  vi find(const string& word){
    int n = 0;
    vi res; res.reserve(sz(word)); // ll count = 0;
    for(char c : word){
      n = N[n].next[c - first];
      res.pb(N[n].end);
      // count += N[n].nmatches;
    }
    return res;
  }
  vector<vi> findAll(const vector<string>& pat,
      const string& word){
    vi r = find(word);
    vector<vi> res(sz(word));
    rep(i, 0, sz(word)){
      int ind = r[i];
      while(ind != -1){
        res[i - sz(pat[ind]) + 1].pb(ind);
        ind = backp[ind];
      }
    }
    return res;
  }
}; // 370928
