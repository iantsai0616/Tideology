#include "../utilities/template.h"
#include "../../content/strings/Eertree.h"
#include "../../content/strings/Manacher.h"
#include "../../content/strings/LyndonFactorization.h"
#include "../../content/strings/BitsetLCS.h"

int main(){
  mt19937 rng(123);
  rep(it, 0, 5000){
    int n = rng()%35, alpha = rng()%6+1;
    Eertree t;
    string s;
    map<string, int> freq;
    vector<string> a(2);
    array<vi, 2> radii{vi(n+1), vi(n)};
    rep(i, 0, n){
      s += char('a'+rng()%alpha);
      t.add(s.back());
      string longest;
      rep(j, 0, i+1){
        string w = s.substr(j);
        if(w != string(w.rbegin(), w.rend())) continue;
        if(longest.empty()) longest = w;
        freq[w]++;
        radii[sz(w)%2][j+sz(w)/2] = sz(w)/2;
      }
      int v = t.last;
      if(v == sz(a)) a.pb(longest);
      assert(a.at(v) == longest && t.len[v] == sz(longest));
      assert(t.nx[t.par[v]][s.back()-'a'] == v);
      assert(a[t.par[v]] == longest.substr(1,sz(longest)-2));
      string link = longest.substr(1);
      while(link != string(link.rbegin(), link.rend())) link.erase(0,1);
      assert(a[t.link[v]] == link);
    }
    assert(manacher(s) == radii);
    t.count();
    assert(sz(t.len) == sz(freq)+2);
    rep(v, 2, sz(t.len)) assert(t.cnt[v] == freq.at(a[v]));
  }
  rep(it, 0, 5000){
    int alpha = 1 + rng()%256;
    string a(rng()%150, 0), b(it%200, 0);
    for(char& c : a) c = rng()%alpha;
    for(char& c : b) c = rng()%alpha;
    vi d(sz(b)+1);
    for(char c : a){
      vi p = d;
      rep(j, 0, sz(b))
        d[j+1] = c == b[j] ? p[j]+1 : max(p[j+1], d[j]);
    }
    assert(lcs(a,b) == d.back());
    assert(lcs(b,a) == d.back());
    auto lt = [](const string& x, const string& y){
      return lexicographical_compare(all(x), all(y), less<char>());
    };
    string joined, prev;
    for(auto w : duval(a)){
      assert(!w.empty() && (prev.empty() || !lt(prev,w)));
      rep(j, 1, sz(w)) assert(lt(w,w.substr(j)));
      joined += w;
      prev = w;
    }
    assert(joined == a);
  }
  cout << "Tests passed!\n";
}
