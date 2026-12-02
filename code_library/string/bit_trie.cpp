const int32_t Log = 32;

struct BitTrie {
   int32_t cur;
   vector<array<int32_t, 2>> nxt;
   vector<array<int32_t, 2>> cnt; 

   BitTrie(int32_t n = 0) {
      cur = 1;
      nxt.reserve((n + 5) * Log);
      cnt.reserve((n + 5) * Log);
      nxt.push_back({-1, -1});
      cnt.push_back({0, 0});
   }

   void insert(int64_t x) {
      int32_t node = 0;
      for (int32_t i = Log - 1; i >= 0; i--) {
         int32_t bt = (x >> i) & 1;
         if (nxt[node][bt] == -1) {
            nxt[node][bt] = cur++;
            nxt.push_back({-1, -1});
            cnt.push_back({0, 0});
         }
         cnt[node][bt]++;        
         node = nxt[node][bt];
      }
   }

   void erase(int64_t x) {
      int32_t node = 0;
      for (int32_t i = Log - 1; i >= 0; i--) {
         int32_t bt = (x >> i) & 1;
         if (nxt[node][bt] == -1 || cnt[node][bt] == 0) return; 
         cnt[node][bt]--;
         node = nxt[node][bt];
      }
   }

   int64_t maxxor(int64_t x) {
      int32_t node = 0;
      int64_t res = 0;
      for (int32_t i = Log - 1; i >= 0; i--) {
         int32_t bt = ((x >> i) & 1) ^ 1; 
         if (nxt[node][bt] != -1 && cnt[node][bt] > 0) {
            res |= (1LL << i);
            node = nxt[node][bt];
         } 
         else if (nxt[node][bt ^ 1] != -1 && cnt[node][bt ^ 1] > 0) {
            node = nxt[node][bt ^ 1];
         } 
         else break; 
      }
      return res;
   }

   int64_t minxor(int64_t x) {
      int32_t node = 0;
      int64_t res = 0;
      for (int32_t i = Log - 1; i >= 0; i--) {
         int32_t bt = (x >> i) & 1; 
         if (nxt[node][bt] != -1 && cnt[node][bt] > 0) {
            node = nxt[node][bt];
         } 
         else if (nxt[node][bt ^ 1] != -1 && cnt[node][bt ^ 1] > 0) {
            res |= (1LL << i);
            node = nxt[node][bt ^ 1];
         } 
         else break; 
      }
      return res;
   }
};
