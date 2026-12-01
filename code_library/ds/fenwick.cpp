struct BIT {
   vector<int> bit;
   int sz;

   BIT(int n) {
      sz = n;
      bit.resize(sz + 10, 0);
   }

   void update(int pos, int v) {
      pos++;
      while (pos <= sz) {
         bit[pos] += v;
         pos += pos & (-pos);
      }
   }

   void update(int l, int r, int v) {
      update(l, v);
      if (r + 1 < sz) update(r + 1, -v);
   }

   int sum(int pos) {
      pos++;
      int s = 0;
      while (pos > 0) {
         s += bit[pos];
         pos -= pos & (-pos);
      }
      return s;
   }

   int query(int l, int r) {
      if (r < l) return 0;
      return sum(r) - sum(l - 1);
   }

   int lower_bound(int k) {
      if (k <= 0) return 0;
      int pos = 0, msb = (31 - __builtin_clz(sz));
      for (int pw = (1 << msb); pw; pw >>= 1) {
         if (pos + pw <= sz && bit[pos + pw] < k) {
            pos += pw;
            k -= bit[pos];
         }
      }
      return pos; 
   }
};
