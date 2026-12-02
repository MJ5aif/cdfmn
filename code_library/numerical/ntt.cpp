constexpr int fow(int a, int b, int mod){
   int ans = 1;
   while(b){
      if(b & 1){
         ans = (ans * a) % mod;
      }

      a = (a * a) % mod;
      b >>= 1LL;
   }

   return ans;
}

constexpr int primitive_root(int p) {
   int x = p - 1, f[32] = {}, c = 0;

   for(int q = 2; q * q <= x; q++){
      if(x % q == 0){
         f[c++] = q;
         while(x % q == 0) x /= q;
      }
   }
   if(x > 1) f[c++] = x;

   for(int g = 2;; g++){
      bool ok = true;
      for(int i = 0; i < c; i++){
         if(fow(g, (p - 1) / f[i], p) == 1){
            ok = false;
            break;
         }
      }
      if(ok) return g;
   }
}


template<int MOD>
struct NTT {
   static constexpr int G = primitive_root(MOD);

   int lim = 0, inv_lim = 1;
   vector<int> rt;

   void init(int n) {
      if (n == lim) return;
      assert(n > 0 && (MOD - 1) % n == 0);

      lim = n;
      inv_lim = fow(n, MOD - 2, MOD);
      rt.assign(max(n, int(2)), 1);

      for (int k = 1; k < n; k <<= 1) {
         int z = fow(G, (MOD - 1) / (2 * k), MOD);
         for (int i = k + 1; i < 2 * k; i++){
            rt[i] = rt[i - 1] * 1LL * z % MOD;
         }
      }
   }

   void dif(vector<int> &a) const {
      for (int len = lim >> 1; len >= 1; len >>= 1) {
         for (int i = 0; i < lim; i += 2 * len) {
            for (int j = 0; j < len; j++) {
               int u = a[i + j], v = a[i + j + len];
               int s = u + v; if (s >= MOD) s -= MOD;
               int d = u - v; if (d < 0) d += MOD;

               a[i + j] = s;
               a[i + j + len] = d * 1LL * rt[len + j] % MOD;
            }
         }
      }
   }

   void dit(vector<int> &a) const {
      for (int len = 1; len < lim; len <<= 1) {
         for (int i = 0; i < lim; i += 2 * len) {
            for (int j = 0; j < len; j++) {
               int u = a[i + j];
               int v = a[i + j + len] * 1LL * rt[len + j] % MOD;

               int s = u + v; if (s >= MOD) s -= MOD;
               int d = u - v; if (d < 0) d += MOD;

               a[i + j] = s;
               a[i + j + len] = d;
            }
         }
      }

      reverse(a.begin() + 1, a.begin() + lim);

      for (int i = 0; i < lim; i++){
         a[i] = a[i] * 1LL * inv_lim % MOD;
      }
   }

   vector<int> multiply(const vector<int> &f, const vector<int> &g){
      if (f.empty() || g.empty()) return {};

      int n = f.size() + g.size() - 1;
      int sz = 1;
      while (sz < n) sz <<= 1;

      init(sz);

      bool sq = (&f == &g);

      vector<int> a(f);
      a.resize(sz);
      dif(a);

      if(sq){
         for (int i = 0; i < sz; i++){
            a[i] = a[i] * 1LL * a[i] % MOD;
         }
      } else{
         vector<int> b(g);
         b.resize(sz);
         dif(b);

         for (int i = 0; i < sz; i++){
            a[i] = a[i] * 1LL * b[i] % MOD;
         }
      }

      dit(a);
      a.resize(n);

      return a;
   }
};
constexpr int mod = 998244353;
NTT<mod> nt;
