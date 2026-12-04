const int LOG_K = 60;
struct PrefixXorBasis {
  vector<int64_t> basis;
  vector<int> pos;

  PrefixXorBasis() {
    basis.assign(LOG_K, 0);
    pos.assign(LOG_K, -1);
  }

  void add(int64_t x, int idx) {
    for (int i = LOG_K - 1; i >= 0; i--) {
      if (!((x >> i) & 1)) continue;
      if (!basis[i]) {
        basis[i] = x;
        pos[i] = idx;
        return;
      }
      if (idx > pos[i]) {
        swap(idx, pos[i]);
        swap(x, basis[i]);
      }
      x ^= basis[i];
    }
  }

  int size(int L) {
    int cnt = 0;
    for (int i = 0; i < LOG_K; i++) {
      if (basis[i] && pos[i] >= L) cnt++;
    }
    return cnt;
  }

  bool possible(int64_t x, int L) {
    for (int i = LOG_K - 1; i >= 0; i--) {
      if (!((x >> i) & 1)) continue;
      if (!basis[i] || pos[i] < L) return false;
      x ^= basis[i];
    }
    return (x == 0);
  }

  int64_t maxxor(int64_t x, int L) {
    for (int i = LOG_K - 1; i >= 0; i--) {
      if (basis[i] && pos[i] >= L) {
        if ((x ^ basis[i]) > x) {
          x ^= basis[i];
        }
      }
    }
    return x;
  }

  int64_t minxor(int64_t x, int L) {
    for (int i = LOG_K - 1; i >= 0; i--) {
      if (basis[i] && pos[i] >= L) {
        if ((x ^ basis[i]) < x) {
          x ^= basis[i];
        }
      }
    }
    return x;
  }

  // count/sum shifts and results must fit int64_t; use modular or wider arithmetic for larger ranges.
  int64_t cntxor(int64_t x, int L, int range_len) {
    if (!possible(x, L)) return 0;
    return (1LL << (range_len - size(L)));
  }

  int64_t sumOfAll(int L, int range_len) {
    if (range_len == 0) return 0;
    int64_t tmp = 0;
    for (int i = 0; i < LOG_K; i++) {
      if (basis[i] && pos[i] >= L) {
        tmp |= basis[i];
      }
    }
    
    return tmp * (1LL << (range_len - 1));
  }

  int64_t kth(int64_t k) {
    int64_t sz = size();
    if (k > (1LL << sz)) return -1;
    k--;
    int64_t ans = 0;
    for (int64_t i = 0; i < sz; i++) {
      if (k >> i & 1) {
        ans ^= basis[i];
      }
    }
    return ans;
  }
};
