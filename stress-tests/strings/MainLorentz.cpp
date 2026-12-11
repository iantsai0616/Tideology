#include "../utilities/template.h"
#include "../utilities/random.h"

#include "../../content/strings/MainLorentz.h"

void test(const string& s){
  int n = sz(s);
  vector<array<int, 3>> res;
  mainLorentz(s, res);
  set<pii> got; // (start, half length)
  long long cnt = 0;
  for(auto [lo, hi, l] : res){
    assert(0 <= lo && lo <= hi && l >= 1 && hi + 2 * l <= n);
    rep(i, lo, hi + 1) got.insert({i, l}), cnt++;
  }
  assert(cnt == sz(got)); // no square reported twice
  set<pii> want;
  rep(i, 0, n) for(int l = 1; i + 2 * l <= n; l++)
    if(s.compare(i, l, s, i + l, l) == 0) want.insert({i, l});
  assert(got == want);
  assert(sz(res) <= n * (32 - __builtin_clz(max(n, 1)))); // O(n log n) groups
}
void gen(string& s, int at, int alpha){
  if(at == sz(s)){ test(s); return; }
  rep(c, 0, alpha){ s[at] = (char)('a' + c); gen(s, at + 1, alpha); }
}
int main(){
  rep(n, 0, 15){ string s(n, 'a'); gen(s, 0, 2); }
  rep(n, 0, 10){ string s(n, 'a'); gen(s, 0, 3); }
  rep(it, 0, 3000){
    int n = randIncl(1, 300), alpha = randIncl(1, 26);
    string s(n, 'a'); for(char& c : s) c = (char)('a' + randRange(alpha));
    test(s);
  }
  string f0 = "a", f1 = "ab"; // Fibonacci strings: many squares
  while(sz(f1) < 1000){ string t = f1 + f0; f0 = f1; f1 = t; test(f1); }
  test(string(1000, 'z'));
  cout << "Tests passed!" << endl;
}
