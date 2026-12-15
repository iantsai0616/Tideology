#include "../utilities/template.h"

#include "../../content/strings/KMP.h"

template<class F>
void gen(string& s, int at, int alpha, F f){
  if(at == sz(s)) f();
  else {
    rep(i, 0, alpha){
      s[at] = (char)('a' + i);
      gen(s, at+1, alpha, f);
    }
  }
}

void test(const string& s){
  vi p = pi(s);
  rep(i, 0, sz(s)){
    int maxlen = -1;
    rep(len, 0, i+1){
      rep(j, 0, len){
        if(s[j] != s[i+1 - len + j]) goto fail;
      }
      maxlen = len;
fail:;
    }
    assert(maxlen == p[i]);
  }
}

int main(){
  mt19937 rng(1);
  rep(it, 0, 20000){
    string s(rng()%35, 0), t(rng()%9, 0);
    for(char& c : s) c = 1+rng()%3;
    for(char& c : t) c = 1+rng()%3;
    vi want;
    rep(i, 0, sz(s)+1) if(s.substr(i, sz(t)) == t) want.pb(i);
    assert(match(s, t) == want);
  }
  // string str; cin >> str; for(auto &x: pi(str)) cout << x; cout << endl;
  // test ~3^12 strings
  rep(n, 0, 13){
    string s(n, 'x');
    gen(s, 0, 3, [&](){
      test(s);
    });
  }
  // then ~4^10 strings
  rep(n, 0, 11){
    string s(n, 'x');
    gen(s, 0, 4, [&](){
      test(s);
    });
  }
  cout<<"Tests passed!"<<endl;
}
