template <typename T = int64_t>
class PST {
   static inline const T ID = 0; 
   T merge(const T& a, const T& b) const {
      return a + b;
   }

   struct Node {
      int l = 0, r = 0;
      T v = ID;
   };

   int n;
   vector<Node> tr;
   vector<int> roots;

   T apply(const T& cur, const T& v, bool add_mode) const {
      return add_mode ? merge(cur, v) : v;
   }

   int build(int tl, int tr_r, const vector<T>& a) {
      int u = (int)tr.size();
      tr.push_back({});
      if (tl == tr_r) {
         tr[u].v = a[tl];
         return u;
      }
      int tm = (tl + tr_r) >> 1;
      int lc = build(tl, tm, a);
      int rc = build(tm + 1, tr_r, a);
      tr[u].l = lc, tr[u].r = rc;
      tr[u].v = merge(tr[lc].v, tr[rc].v);
      return u;
   }

   int upd(int prev, int tl, int tr_r, int pos, const T& val, bool add_mode) {
      int u = (int)tr.size();
      tr.push_back(tr[prev]);
      if (tl == tr_r) {
         tr[u].v = apply(tr[u].v, val, add_mode);
         return u;
      }
      int tm = (tl + tr_r) >> 1;
      if (pos <= tm) {
         int lc = upd(tr[prev].l, tl, tm, pos, val, add_mode);
         tr[u].l = lc;
      } else {
         int rc = upd(tr[prev].r, tm + 1, tr_r, pos, val, add_mode);
         tr[u].r = rc;
      }
      tr[u].v = merge(tr[tr[u].l].v, tr[tr[u].r].v);
      return u;
   }

   T qry(int u, int tl, int tr_r, int ql, int qr) const {
      if (!u || ql > tr_r || qr < tl) return ID;
      if (ql <= tl && tr_r <= qr) return tr[u].v;
      int tm = (tl + tr_r) >> 1;
      return merge(qry(tr[u].l, tl, tm, ql, qr), qry(tr[u].r, tm + 1, tr_r, ql, qr));
   }

   int kth(int ul, int ur, int tl, int tr_r, T k) const {
      if (tl == tr_r) return tl;
      int tm = (tl + tr_r) >> 1;
      T left_cnt = tr[tr[ur].l].v - tr[tr[ul].l].v;
      if (k <= left_cnt) return kth(tr[ul].l, tr[ur].l, tl, tm, k);
      return kth(tr[ul].r, tr[ur].r, tm + 1, tr_r, k - left_cnt);
   }

public:
   PST(int _n, int max_nodes = 0) : n(_n) {
      tr.reserve(max_nodes ? max_nodes : 22 * n + 5);
      tr.push_back({0, 0, ID}); 
      roots.push_back(0);       
   }

   void init(const vector<T>& a) {
      roots[0] = build(0, n - 1, a);
   }

   int update(int ver, int pos, const T& val, bool add_mode = false) {
      roots.push_back(upd(roots[ver], 0, n - 1, pos, val, add_mode));
      return (int)roots.size() - 1;
   }

   T query(int ver, int ql, int qr) const {
      return qry(roots[ver], 0, n - 1, ql, qr);
   }

   // K-th smallest in (ver_r - ver_l), 1-indexed k (for frequency trees)
   int query_kth(int ver_l, int ver_r, T k) const {
      return kth(roots[ver_l], roots[ver_r], 0, n - 1, k);
   }
   int ver() const { return (int)roots.size() - 1; }
};
