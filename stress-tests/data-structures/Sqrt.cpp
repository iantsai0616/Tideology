#include "../utilities/template.h"
#include "../../content/data-structures/Sqrt.h"

int main(){
  mt19937 rng(17);
  // go covers exactly [l, r] clipped to [1, n], blocks in order, full/part correct
  rep(n, 1, 40) rep(B, 0, 8) rep(it, 0, 200){
    Sqrt s(n, B);
    assert(s.L(1) == 1 && s.R(s.m) == n);
    rep(b, 1, s.m) assert(s.R(b) + 1 == s.L(b + 1));
    rep(i, 1, n + 1) assert(s.L(s.id(i)) <= i && i <= s.R(s.id(i)));
    int l = (int)(rng() % (n + 6)) - 2, r = (int)(rng() % (n + 6)) - 2;
    vi seen; int last = 0;
    s.go(l, r, [&](int b, int x, int y){
      assert(b > last); last = b; assert(s.L(b) <= x && x <= y && y <= s.R(b));
      assert(!(x == s.L(b) && y == s.R(b)));
      rep(i, x, y + 1) seen.pb(i); },
      [&](int b){ assert(b > last); last = b; rep(i, s.L(b), s.R(b) + 1) seen.pb(i); });
    vi want; rep(i, max(l, 1), min(r, n) + 1) want.pb(i);
    assert(seen == want);
  }
  // range add, range sum, count < v (sorted blocks), first index >= v
  rep(it, 0, 2000){
    int n = rng()%40+1; Sqrt s(n, rng()%3 ? 0 : rng()%6+1);
    vector<ll> a(n + 1), tg(s.m + 1), sum(s.m + 1), brute(n + 1);
    vector<vector<ll>> srt(s.m + 1);
    rep(i, 1, n + 1) a[i] = brute[i] = (ll)(rng()%21) - 10;
    auto push = [&](int b){ rep(i, s.L(b), s.R(b) + 1) a[i] += tg[b]; tg[b] = 0; };
    auto build = [&](int b){ srt[b].assign(a.begin() + s.L(b), a.begin() + s.R(b) + 1);
      sort(all(srt[b])); sum[b] = accumulate(all(srt[b]), 0LL); };
    rep(b, 1, s.m + 1) build(b);
    rep(q, 0, 300){
      int l = rng()%n+1, r = rng()%n+1; if(l > r) swap(l, r);
      ll v = (ll)(rng()%21) - 10; int ty = rng()%4;
      if(ty == 0){
        s.go(l, r, [&](int b, int x, int y){ push(b); rep(i, x, y + 1) a[i] += v; build(b); },
          [&](int b){ tg[b] += v; });
        rep(i, l, r + 1) brute[i] += v;
      } else if(ty == 1){
        ll w = 0, z = 0; rep(i, l, r + 1) z += brute[i];
        s.go(l, r, [&](int b, int x, int y){ rep(i, x, y + 1) w += a[i] + tg[b]; },
          [&](int b){ w += sum[b] + tg[b] * (s.R(b) - s.L(b) + 1); });
        assert(w == z);
      } else if(ty == 2){
        int w = 0, z = 0; rep(i, l, r + 1) z += brute[i] < v;
        s.go(l, r, [&](int b, int x, int y){ rep(i, x, y + 1) w += a[i] + tg[b] < v; },
          [&](int b){ w += lower_bound(all(srt[b]), v - tg[b]) - srt[b].begin(); });
        assert(w == z);
      } else {
        int z = -1; rep(i, l, r + 1) if(brute[i] >= v){ z = i; break; }
        int w = -1;
        s.go(l, r, [&](int b, int x, int y){ rep(i, x, y + 1) if(w < 0 && a[i] + tg[b] >= v) w = i; },
          [&](int b){ if(w < 0 && srt[b].back() + tg[b] >= v)
            rep(i, s.L(b), s.R(b) + 1) if(w < 0 && a[i] + tg[b] >= v) w = i; });
        assert(w == z);
      }
    }
  }
  // hull problem: delete min a (smallest index on ties); after it a_i -= b_i, before it a_i -= C
  rep(it, 0, 3000){
    int n = rng()%30+1; ll R = rng()%2 ? 3 : 1000000000, C = rng()%(R+1);
    Sqrt s(n, rng()%3 ? 0 : rng()%6+1);
    vector<ll> a(n + 1), b(n + 1), K(s.m + 1), D(s.m + 1);
    vector<bool> dead(n + 1); vector<vi> h(s.m + 1); vi ptr(s.m + 1);
    rep(i, 1, n + 1) a[i] = (ll)(rng()%(2*R+1)) - R, b[i] = rng()%(R+1);
    sort(b.begin() + 1, b.end(), greater<ll>());
    auto wa = a; vector<bool> wd(n + 1);
    auto push = [&](int c){ rep(i, s.L(c), s.R(c) + 1) a[i] -= K[c] * b[i] + D[c]; K[c] = D[c] = 0; };
    auto build = [&](int c){
      auto bad = [&](int x, int m, int y){
        return (__int128)(a[y]-a[x]) * (b[m]-b[x]) <= (__int128)(a[m]-a[x]) * (b[y]-b[x]); };
      h[c].clear(), ptr[c] = 0;
      for(int i = s.R(c); i >= s.L(c); i--) if(!dead[i]){
        if(sz(h[c]) && b[h[c].back()] == b[i]){ if(a[i] > a[h[c].back()]) continue; h[c].pop_back(); }
        while(sz(h[c]) > 1 && bad(h[c][sz(h[c]) - 2], h[c].back(), i)) h[c].pop_back();
        h[c].pb(i);
      }
    };
    auto val = [&](int c, int i){ return a[i] - K[c] * b[i]; };
    rep(c, 1, s.m + 1) build(c);
    rep(q, 0, n){
      int want = -1; rep(i, 1, n + 1) if(!wd[i] && (want < 0 || wa[i] < wa[want])) want = i;
      wd[want] = 1; rep(i, want + 1, n + 1) wa[i] -= b[i]; rep(i, 1, want) wa[i] -= C;
      pair<ll, int> best{LLONG_MAX, -1};
      rep(c, 1, s.m + 1) if(sz(h[c])){
        int& p = ptr[c];
        while(p + 1 < sz(h[c]) && val(c, h[c][p + 1]) <= val(c, h[c][p])) p++;
        best = min(best, {val(c, h[c][p]) - D[c], h[c][p]});
      }
      int p = best.second, c = s.id(p);
      assert(p == want);
      push(c), dead[p] = 1, build(c);
      s.go(p + 1, n, [&](int c, int x, int y){ push(c); rep(i, x, y + 1) a[i] -= b[i]; build(c); },
        [&](int c){ K[c]++; });
      s.go(1, p - 1, [&](int c, int x, int y){ push(c); rep(i, x, y + 1) a[i] -= C; build(c); },
        [&](int c){ D[c] += C; });
    }
  }
  cout << "Tests passed!\n";
}
