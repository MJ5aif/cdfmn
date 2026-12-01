template<typename T> struct HLD{
   int n, timer; vector<vector<int>> g;
   vector<int> par, depth, heavy, head, pos, sz_n;
   vector<T> flat; segTree<T> seg;

   HLD(int n): n(n), timer(0), g(n+1), par(n+1), depth(n+1), heavy(n+1, -1), head(n+1), pos(n+1), sz_n(n+1) {}
   void add_edge(int u, int v) { g[u].push_back(v); g[v].push_back(u); }
   
   int dfs(int u, int p) {
      par[u] = p; sz_n[u] = 1; int mx = 0;
      for (int v : g[u]) if (v != p) {
         depth[v] = depth[u] + 1; int sub = dfs(v, u);
         sz_n[u] += sub; if (sub > mx) mx = sub, heavy[u] = v;
      }
      return sz_n[u];
   }
   void dec(int u, int h, const vector<T>& val) {
      head[u] = h; pos[u] = ++timer; flat[timer] = val[u];
      if (heavy[u] != -1) dec(heavy[u], h, val);
      for (int v : g[u]) if (v != par[u] && v != heavy[u]) dec(v, v, val);
   }
   void init(const vector<T>& val, int root = 1) {
      flat.assign(n + 1, 0); dfs(root, 0); timer = 0; dec(root, root, val);
      seg = segTree<T>(n + 1);
      for(int i = 1; i <= n; i++) seg.update(i, i, flat[i]);
   }
   
   void upd_path(int u, int v, T add) {
      while (head[u] != head[v]) {
         if (depth[head[u]] < depth[head[v]]) swap(u, v);
         seg.update(pos[head[u]], pos[u], add); u = par[head[u]];
      }
      if (depth[u] > depth[v]) swap(u, v);
      seg.update(pos[u], pos[v], add);
   }

   T qry_path(int u, int v) {
      T res = 0;
      while (head[u] != head[v]) {
         if (depth[head[u]] < depth[head[v]]) swap(u, v);
         res += seg.query(pos[head[u]], pos[u]); u = par[head[u]];
      }
      if (depth[u] > depth[v]) swap(u, v);
      return res + seg.query(pos[u], pos[v]);
   }

   void upd_sub(int u, T add) { seg.update(pos[u], pos[u] + sz_n[u] - 1, add); }

   T qry_sub(int u) { return seg.query(pos[u], pos[u] + sz_n[u] - 1); }

   void set_val(int u, T val) { T cur = seg.query(pos[u], pos[u]); seg.update(pos[u], pos[u], val - cur); }

   int lca(int u, int v) {
      while (head[u] != head[v]) {
         if (depth[head[u]] < depth[head[v]]) swap(u, v);
         u = par[head[u]];
      }
      return depth[u] < depth[v] ? u : v;
   }
};
