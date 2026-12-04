struct custom_hash {
   static uint64_t sm64(uint64_t x) {
      x += 0x9e3779b97f4a7c15;
      x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
      x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
      return x ^ (x >> 31);
   }
   size_t operator()(uint64_t x) const {
      static const uint64_t R = chrono::steady_clock::now().time_since_epoch().count();
      return sm64(x + R);
   }
   size_t operator()(string_view s) const {
      size_t h = s.size();
      for (unsigned char c : s) h = (*this)(h ^ c);
      return h;
   }
   template <class T1, class T2>
   size_t operator()(const pair<T1, T2>& p) const {
      size_t h1 = (*this)(p.first), h2 = (*this)(p.second);
      return h1 ^ (h2 + 0x9e3779b97f4a7c15ULL + (h1 << 6) + (h1 >> 2));
   }
   template <class... Ts>
   size_t operator()(const tuple<Ts...>& t) const {
      size_t s = 0;
      apply([&](const auto&... e) { ((s ^= (*this)(e) + 0x9e3779b97f4a7c15ULL + (s << 6) + (s >> 2)), ...); }, t);
      return s;
   }
   template <class T>
   size_t operator()(const vector<T>& v) const {
      size_t s = v.size();
      for (const auto& x : v) s ^= (*this)(x) + 0x9e3779b97f4a7c15ULL + (s << 6) + (s >> 2);
      return s;
   }
};
#include <ext/pb_ds/assoc_container.hpp>
using namespace __gnu_pbds;
// Map equivalent (unordered_map<Key, Val, custom_hash>)
gp_hash_table<int, int, custom_hash> mp;
gp_hash_table<pair<int, int>, long long, custom_hash> pair_mp;
// Set equivalent (unordered_set<Key, custom_hash>)
gp_hash_table<int, null_type, custom_hash> st;
