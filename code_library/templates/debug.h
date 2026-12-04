#ifdef LOCAL
void _dbg(int l, string_view s, auto&&... x) {
   auto p = [](this auto&& p, auto&& v) -> void {
      if constexpr (requires { v.first; })
         cerr << '{', p(v.first), cerr << ", ", p(v.second), cerr << '}';
      else if constexpr (requires { v.begin(); } && !requires { v.npos; }) {
         cerr << '{'; int f = 0;
         for (auto&& i : v) cerr << (f++ ? ", " : ""), p(i);
         cerr << '}';
      } else cerr << v;
   };
   cerr << l << ":\n";
   size_t i = 0, c;
   ((c = s.find(',', i), i = s.find_first_not_of(' ', i),
     cerr << '[' << s.substr(i, c - i) << "] = [", p(x), cerr << "]\n",
     i = c + 1), ...);
   cerr << '\n';
}
#define dbg(...) _dbg(__LINE__, #__VA_ARGS__, __VA_ARGS__)
#else
#define dbg(...)
#endif
