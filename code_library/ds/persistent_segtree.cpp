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
   vector<Node> st;
   vector<int> roots;

   T apply(const T& cur, const T& v, bool add_mode) const {
      return add_mode ? merge(cur, v) : v;
   }

   int build(int tl, int tr, const vector<T>& a) {
      int u = (int)st.size();
      st.push_back({});
      if (tl == tr) {
         st[u].v = a[tl];
         return u;
      }
      int tm = (tl + tr) >> 1;
      int lc = build(tl, tm, a);
      int rc = build(tm + 1, tr, a);
      st[u].l = lc, st[u].r = rc;
      st[u].v = merge(st[lc].v, st[rc].v);
      return u;
   }

   int upd(int prev, int tl, int tr, int pos, const T& val, bool add_mode) {
      int u = (int)st.size();
      st.push_back(st[prev]);
      if (tl == tr) {
         st[u].v = apply(st[u].v, val, add_mode);
         return u;
      }
      int tm = (tl + tr) >> 1;
      if (pos <= tm) {
         int lc = upd(st[prev].l, tl, tm, pos, val, add_mode);
         st[u].l = lc;
      } else {
         int rc = upd(st[prev].r, tm + 1, tr, pos, val, add_mode);
         st[u].r = rc;
      }
      st[u].v = merge(st[st[u].l].v, st[st[u].r].v);
      return u;
   }

   T qry(int u, int tl, int tr, int ql, int qr) const {
      if (!u || ql > tr || qr < tl) return ID;
      if (ql <= tl && tr <= qr) return st[u].v;
      int tm = (tl + tr) >> 1;
      return merge(qry(st[u].l, tl, tm, ql, qr), qry(st[u].r, tm + 1, tr, ql, qr));
   }

   int kth(int ul, int ur, int tl, int tr, T k) const {
      if (tl == tr) return tl;
      int tm = (tl + tr) >> 1;
      T left_cnt = st[st[ur].l].v - st[st[ul].l].v;
      if (k <= left_cnt) return kth(st[ul].l, st[ur].l, tl, tm, k);
      return kth(st[ul].r, st[ur].r, tm + 1, tr, k - left_cnt);
   }

public:
   PST(int _n, int max_nodes = 0) : n(_n) {
      st.reserve(max_nodes ? max_nodes : 22 * n + 5);
      st.push_back({0, 0, ID}); 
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
