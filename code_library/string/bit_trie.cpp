const int32_t Log = 30; 
 
struct BitTrie {
   vector<array<int32_t, 3>> t; // t[node][2] -> cnt
 
   BitTrie(int32_t n = 0) {
      t.reserve((size_t)n * Log + 2);
      t.push_back({0, 0, 0}); 
      t.push_back({0, 0, 0}); 
   }
 
   void insert(int32_t x) {
      int32_t node = 1;
      for (int32_t i = Log - 1; i >= 0; i--) {
         int32_t b = (x >> i) & 1;
         if (!t[node][b]) {
            t[node][b] = t.size();
            t.push_back({0, 0, 0});
         }
         node = t[node][b];
         t[node][2]++;
      }
   }
 
   void erase(int32_t x) {
      int32_t node = 1;
      for (int32_t i = Log - 1; i >= 0; i--) {
         node = t[node][(x >> i) & 1];
         t[node][2]--;
      }
   }
 
   int32_t maxxor(int32_t x) {
      int32_t node = 1, res = 0;
      for (int32_t i = Log - 1; i >= 0; i--) {
         int32_t b = ((x >> i) & 1) ^ 1;
         int32_t c = t[node][b];
         if (c && t[c][2]) { res |= 1 << i; node = c; }
         else node = t[node][b ^ 1];
      }
      return res;
   }
 
   int32_t minxor(int32_t x) {
      int32_t node = 1, res = 0;
      for (int32_t i = Log - 1; i >= 0; i--) {
         int32_t b = (x >> i) & 1;
         int32_t c = t[node][b];
         if (c && t[c][2]) node = c;
         else { res |= 1 << i; node = t[node][b ^ 1]; }
      }
      return res;
   }
 
   int64_t countGE(int32_t x, int32_t k) {
      int32_t node = 1;
      int64_t res = 0;
      for (int32_t i = Log - 1; i >= 0; i--) {
         int32_t xb = (x >> i) & 1, kb = (k >> i) & 1;
         if (!kb) res += t[t[node][xb ^ 1]][2];
         node = t[node][xb ^ kb];
         if (!node || !t[node][2]) return res;
      }
      return res + t[node][2]; 
   }
};
