template <class T = int32_t>
struct LCA {
   T n;
   vector<vector<T>> g;
   vector<T> dep, tin;
   vector<array<T, 2>> eu;
   vector<vector<array<T, 2>>> st;
 
   LCA(T n) : n(n), g(n + 1), dep(n + 1), tin(n + 1) {}
 
   void add_edge(T u, T v) {
      g[u].push_back(v);
      g[v].push_back(u);
   }
 
   void dfs(T u, T p, T d) {
      dep[u] = d;
      tin[u] = eu.size();
      eu.push_back({d, u});
      for (T v : g[u]) if (v != p) {
         dfs(v, u, d + 1);
         eu.push_back({d, u});
      }
   }
 
   void build(T root = 1) {
      eu.clear();
      dfs(root, 0, 0);
      T m = eu.size(), K = __lg(m) + 1;
      st.assign(K, eu);
      for (T k = 1; k < K; k++){
         for (T i = 0; i + (1 << k) <= m; i++){
            st[k][i] = min(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);
         }
      }
   }
 
   T lca(T u, T v) {
      T l = tin[u], r = tin[v];
      if (l > r) swap(l, r);
      T k = __lg(r - l + 1);
      return min(st[k][l], st[k][r - (1 << k) + 1])[1];
   }
 
   T dist(T u, T v) { return dep[u] + dep[v] - 2 * dep[lca(u, v)]; }
};
