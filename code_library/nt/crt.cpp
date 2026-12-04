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
