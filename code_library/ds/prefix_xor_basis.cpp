struct XorBasis {
    static constexpr int LOG = 60;
    vector<int64_t> b;
    vector<int> pos;
    int N = 0;

    XorBasis() { clear(); }

    void clear() {
        b.assign(LOG, 0);
        pos.assign(LOG, -1);
        N = 0;
    }

    // idx = -1: normal basis; idx = i (0-indexed): prefix basis
    void add(int64_t x, int idx = -1) {
        if (idx == -1) idx = N;
        N++;
        for (int i = LOG - 1; i >= 0; i--) {
            if (!((x >> i) & 1)) continue;
            if (!b[i]) {
                b[i] = x;
                pos[i] = idx;
                return;
            }
            if (idx > pos[i]) {
                swap(idx, pos[i]);
                swap(x, b[i]);
            }
            x ^= b[i];
        }
    }

    // Basis dimension (indices >= L)
    int size(int L = 0) const {
        int c = 0;
        for (int i = 0; i < LOG; i++)
            if (b[i] && pos[i] >= L) c++;
        return c;
    }

    // Can x be formed using indices >= L?
    bool possible(int64_t x, int L = 0) const {
        for (int i = LOG - 1; i >= 0; i--) {
            if (!((x >> i) & 1)) continue;
            if (!b[i] || pos[i] < L) return false;
            x ^= b[i];
        }
        return x == 0;
    }

    // Max (x ^ subset_XOR) for indices >= L
    int64_t maxxor(int64_t x = 0, int L = 0) const {
        for (int i = LOG - 1; i >= 0; i--)
            if (b[i] && pos[i] >= L) x = max(x, x ^ b[i]);
        return x;
    }

    // Min (x ^ subset_XOR) for indices >= L
    int64_t minxor(int64_t x = 0, int L = 0) const {
        for (int i = LOG - 1; i >= 0; i--)
            if (b[i] && pos[i] >= L) x = min(x, x ^ b[i]);
        return x;
    }

    // Subsets with XOR == x (overflows if len - size(L) >= 62)
    int64_t cntxor(int64_t x, int L = 0, int len = -1) const {
        if (len == -1) len = N - L;
        if (!possible(x, L)) return 0;
        return int64_t(1) << (len - size(L));
    }

    // Sum of all 2^len subset XORs (overflows if len >= 62)
    int64_t sumOfAll(int L = 0, int len = -1) const {
        if (len == -1) len = N - L;
        if (len == 0) return 0;
        int64_t t = 0;
        for (int i = 0; i < LOG; i++)
            if (b[i] && pos[i] >= L) t |= b[i];
        return t * (int64_t(1) << (len - 1));
    }

    // k-th smallest distinct XOR (1-indexed; k=1 -> 0)
    int64_t kth(int64_t k, int L = 0) const {
        vector<int64_t> v;
        for (int i = 0; i < LOG; i++)
            if (b[i] && pos[i] >= L) v.push_back(b[i]); // ascending MSB

        int sz = (int)v.size();
        if (k < 1 || k > (int64_t(1) << sz)) return -1;

        // Reduce to echelon form
        for (int i = 0; i < sz; i++) {
            int hb = 63 - __builtin_clzll(uint64_t(v[i]));
            for (int j = i + 1; j < sz; j++)
                if ((v[j] >> hb) & 1) v[j] ^= v[i];
        }

        k--;
        int64_t ans = 0;
        for (int i = 0; i < sz; i++)
            if ((k >> i) & 1) ans ^= v[i];
        return ans;
    }
};
