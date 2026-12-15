/**
 * Author: Emil Lenngren, Simon Lindholm
 * Date: 2011-11-29
 * License: CC0
 * Source: folklore
 * Description: 2-SAT on vars [0, N), literal \texttt{\tilde{}x} = not x. solve() returns false if
 *  unsatisfiable, else values[i] (0/1) satisfies all clauses.
 * Usage: TwoSat ts(N); ts.either(0, \tilde3); // x0 or not x3
 *  ts.setValue(2); ts.atMostOne({0, \tilde1, 2});
 *  bool ok = ts.solve(); // ts.addVar() adds a var
 * Time: O(N+E), N = vars, E = clauses
 * Status: stress-tested
 */
#pragma once

#include "SCC.h"

struct TwoSat {
  int N;
  vector<vi> gr;
  vi values; // 0 = false, 1 = true

  TwoSat(int n = 0) : N(n), gr(2*n){}

  int addVar(){ // (optional)
    gr.emplace_back();
    gr.emplace_back();
    return N++;
  }

  void either(int f, int j){
    f = max(2*f, -1-2*f);
    j = max(2*j, -1-2*j);
    gr[f].push_back(j^1);
    gr[j].push_back(f^1);
  }
  void setValue(int x){ either(x, x); } // cbc333

  void atMostOne(const vi& li){ // (optional)
    if(sz(li) <= 1) return;
    int cur = ~li[0];
    rep(i, 2, sz(li)){
      int next = addVar();
      either(cur, ~li[i]);
      either(cur, next);
      either(~li[i], next);
      cur = ~next;
    }
    either(cur, ~li[1]);
  } // 10f2ea

  bool solve(){
    SCC s(2*N);
    s.g.swap(gr);
    rep(i, 0, 2*N) for(int j : s.g[i]) s.rg[j].pb(i);
    s.build(); s.g.swap(gr);
    auto &comp = s.sccid;
    values.resize(N);
    rep(i, 0, N){
      if(comp[2*i] == comp[2*i+1]) return 0;
      values[i] = comp[2*i] > comp[2*i+1];
    }
    return 1;
  }
}; // eb8596
