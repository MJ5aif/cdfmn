struct Info { int s = 0; };
Info operator+(const Info &a, const Info &b) {
    return {a.s + b.s};
}
struct segTree {
    int n;
    struct lazy { int lz = 0, lz2 = 0; };
    vector<Info> st;
    vector<lazy> l;
    void init(int sz) {
        n = sz;
        st.assign(4 * n, {});
        l.assign(4 * n, {});
    }
    void apply(int i, lazy t, int l2, int r2) {
        st[i].s += (r2 - l2 + 1) * t.lz + t.lz2 * (r2 * (r2 + 1) / 2 - l2 * (l2 - 1) / 2);
        l[i].lz += t.lz, l[i].lz2 += t.lz2;
    }
    void push(int i, int l2, int m2, int r2) {
        apply(2 * i, l[i], l2, m2);
        apply(2 * i + 1, l[i], m2 + 1, r2);
        l[i] = {};
    }
    void modify(int l1, Info x, int i, int l2, int r2) {
        if (l2 == r2) { st[i] = x; return; }
        int m2 = (l2 + r2) / 2;
        push(i, l2, m2, r2);
        if (l1 <= m2) modify(l1, x, 2 * i, l2, m2);
        else modify(l1, x, 2 * i + 1, m2 + 1, r2);
        st[i] = st[2 * i] + st[2 * i + 1];
    }
    void modify(int l1, Info x) { modify(l1, x, 1, 0, n - 1); }
    Info query(int l1, int r1, int i, int l2, int r2) {
        if (l1 <= l2 && r2 <= r1) return st[i];
        int m2 = (l2 + r2) / 2;
        push(i, l2, m2, r2);
        Info ans;
        if (l1 <= m2) ans = ans + query(l1, r1, 2 * i, l2, m2);
        if (m2 < r1) ans = ans + query(l1, r1, 2 * i + 1, m2 + 1, r2);
        return ans;
    }
    Info query(int l1, int r1) { return query(l1, r1, 1, 0, n - 1); }
    void update(int l1, int r1, lazy t, int i, int l2, int r2) {
        if (l1 <= l2 && r2 <= r1) { apply(i, t, l2, r2); return; }
        int m2 = (l2 + r2) / 2;
        push(i, l2, m2, r2);
        if (l1 <= m2) update(l1, r1, t, 2 * i, l2, m2);
        if (m2 < r1) update(l1, r1, t, 2 * i + 1, m2 + 1, r2);
        st[i] = st[2 * i] + st[2 * i + 1];
    }
    void update(int l1, int r1, lazy t) { update(l1, r1, t, 1, 0, n - 1); }
    template <class F>
    int findLast(int l1, int r1, F &pred, int i, int l2, int r2) {
        if (r2 < l1 || r1 < l2) return -1;
        if (l1 <= l2 && r2 <= r1 && !pred(st[i])) return -1;
        if (l2 == r2) return l2;
        int m2 = (l2 + r2) / 2;
        push(i, l2, m2, r2);
        int res = findLast(l1, r1, pred, 2 * i + 1, m2 + 1, r2);
        if (res == -1) res = findLast(l1, r1, pred, 2 * i, l2, m2);
        return res;
    }
    template <class F>
    int findLast(int l1, int r1, F pred) { return findLast(l1, r1, pred, 1, 0, n - 1); }
};
