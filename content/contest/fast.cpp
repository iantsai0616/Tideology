// Optional on AVX2 judges only:
// #pragma GCC optimize("O3,unroll-loops")
// #pragma GCC target("popcnt,avx2")
// ASCII integers, do not mix with cin/cout.
inline int RC(){
  static unsigned char b[65536];
  static int i, n;
  if(i == n) i = 0, n = fread(b, 1, sizeof b, stdin);
  return i < n ? b[i++] : -1;
}
inline ll R(){ // 0 on EOF
  int c = RC();
  while(c != -1 && c <= ' ') c = RC();
  bool neg = c == '-';
  if(neg || c == '+') c = RC();
  unsigned long long x = 0;
  while('0' <= c && c <= '9') x = x*10 + c-'0', c = RC();
  return neg ? -x : x;
}
char OB[65536]; int OP;
void flushOut(){ fwrite(OB, 1, OP, stdout); OP = 0; }
struct Fl{ ~Fl(){ flushOut(); } } fl_;
inline void W(ll n, char sep = 0){
  if(OP > 65500) flushOut();
  unsigned long long u = n;
  if(n < 0) OB[OP++] = '-', u = -u;
  int i = OP;
  do OB[OP++] = '0' + u%10, u /= 10; while(u);
  reverse(OB+i, OB+OP);
  if(sep) OB[OP++] = sep;
}
