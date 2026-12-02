struct FFT{
   using i64 = int64_t;
   static constexpr double PI = acos(-1.0);
   struct base{
      double a, b;
      base(double a = 0, double b = 0) : a(a), b(b){}

      base operator + (const base &c) const{
         return{a + c.a, b + c.b};
      }

      base operator - (const base &c) const{
         return{a - c.a, b - c.b};
      }

      base operator * (const base &c) const{
         return{a * c.a - b * c.b, a * c.b + b * c.a};
      }
   };

   void fft(vector<base> &p, bool inv = false){
      int n = p.size(), j = 0;

      for (int i = 1; i < n - 1; i++){
         for (int k = n >> 1; (j ^= k) < k; k >>= 1){}
         if (i < j) swap(p[i], p[j]);
      }

      for (int len = 2; len <= n; len <<= 1){
         double ang = 2 * PI / len * (inv ? 1 : -1);
         base wn(cos(ang), sin(ang));

         for (int i = 0; i < n; i += len){
            base w(1);
            for (int j = 0; j < len / 2; j++){
               base u = p[i + j];
               base v = p[i + j + len / 2] * w;

               p[i + j] = u + v;
               p[i + j + len / 2] = u - v;

               w = w * wn;
            }
         }
      }

      if (inv){
         for (auto &x : p){
            x.a /= n, x.b /= n;
         }
      }
   }

   vector<i64> mul(const vector<i64> &a, const vector<i64> &b){
      if (a.empty() || b.empty()) return{};

      int n = a.size(), m = b.size(), t = n + m - 1, sz = 1;
      while (sz < t) sz <<= 1;

      vector<base> x(sz), y(sz);

      for (int i = 0; i < n; i++) x[i].a = a[i];
      for (int i = 0; i < m; i++) y[i].a = b[i];

      fft(x), fft(y);

      for (int i = 0; i < sz; i++) x[i] = x[i] * y[i];

      fft(x, true);

      vector<i64> res(t);
      for (int i = 0; i < t; i++) res[i] = llround(x[i].a);

      return res;
   }
};
