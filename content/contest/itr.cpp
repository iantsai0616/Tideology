// ./itr in: secret in file argv[1]; exit 0 = AC. Ex: guess n
signed main(signed, char** v){
  ifstream in(v[1]); ll n, x; in >> n;
  string t;
  for(int q = 0; cin >> t >> x; ){
    if(t == "!") return x == n ? 0 : (cerr << "WA\n", 1);
    if(++q > 30) return cerr << "too many queries\n", 1;
    cout << (x < n ? "<" : x > n ? ">" : "=") << endl; // flush!
  }
  return cerr << "EOF/TLE\n", 1;
}
