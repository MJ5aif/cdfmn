array<T, 2> CRT(T a1, T m1, T a2, T m2){
   T p, q;
   T g = extended_euclid(m1, m2, p, q);
   
   if (a1 % g != a2 % g) return {0, -1};
   
   T m = (m1 / g) * m2; 
   p = (p % m + m) % m;
   q = (q % m + m) % m;
   
   T res = (p * a2 % m * (m1 / g) % m + q * a1 % m * (m2 / g) % m) % m;
   return {res, m};
}

array<int, 2> intersect(int a1, int d1, int a2, int d2) {
   auto combined = CRT(a1 % d1, d1, a2 % d2, d2);
   int a = (int)combined[0];
   int d = (int)combined[1];
   
   if (d == -1) return {0, 0}; 
   
   int st = max(a1, a2);
   
   if (a < st) {
      a += ((st - a + d - 1) / d) * d;
   }
   
   return {a, d};
}

T norm(T a, T m) {
   a %= m;
   return a < 0 ? a + m : a;
}

// Solves x ≡ a[i] (mod m[i]) for i = 0..n-1
// Returns {x, lcm}, or {0, -1} if no solution exists
array<T, 2> CRT_all(const vector<int64_t>& a, const vector<int64_t>& m) {
   T cur_a = 0, cur_m = 1;
   for (int i = 0; i < (int)a.size(); i++) {
      T ai = norm(a[i], m[i]);
      auto [nxt_a, nxt_m] = CRT(cur_a, cur_m, ai, m[i]);
      if (nxt_m == -1) return {0, -1};
      cur_a = nxt_a;
      cur_m = nxt_m;
   }
   return {cur_a, cur_m};
}

