#ifdef LOCAL
void _dbg(int l, string s, auto&&... x) {
   auto p = [](this auto&& p, auto&& v) {
      if constexpr (requires { v.first; }) {
         cerr << '{'; p(v.first); cerr << ", "; p(v.second); cerr << '}';
      } else if constexpr (requires { v.begin(); } && !requires { v.npos; }) {
         cerr << '{';
         int f = 0;
         for (auto&& i : v) {
            cerr << (f++ ? ", " : "");
            p(i);
         }
         cerr << '}';
      } else cerr << v;
   };
   cerr << l << ":\n";
   stringstream ss(s);
   string n;
   auto out = [&](auto&& v) {
      getline(ss, n, ',');
      if (n[0] == ' ') n.erase(0, 1);
      cerr << '[' << n << "] = [";
      p(v);
      cerr << "]\n";
   };
   (out(x), ...);
   cerr << '\n';
}
#define dbg(...) _dbg(__LINE__, #__VA_ARGS__, __VA_ARGS__)
#else
#define dbg(...)
#endif
