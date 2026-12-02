struct Centroid {
  int n, croot = -1;
  vector<vector<int>> adj, ctree;
  vector<int> sz, cpar, clvl, dead;
  Centroid(int n) : n(n) {
    adj.assign(n, {});
    ctree.assign(n, {});
    sz.assign(n, 0);
    dead.assign(n, 0);
    cpar.assign(n, -1);
    clvl.assign(n, 0);
  }
  void add_edge(int u, int v) {
    adj[u].push_back(v);
    adj[v].push_back(u);
  }
  int dfs_sz(int u, int p) {
    sz[u] = 1;
    for (int v : adj[u])
      if (v != p && !dead[v]) sz[u] += dfs_sz(v, u);
    return sz[u];
  }
  int find_cen(int u, int p, int tot) {
    for (int v : adj[u]) {
      if (v != p && !dead[v] && sz[v] * 2 > tot) return find_cen(v, u, tot);
    }
    return u;
  }
  int decompose(int u, int p) {
    int tot = dfs_sz(u, -1);
    int c = find_cen(u, -1, tot);
    dead[c] = 1;
    cpar[c] = p;
    clvl[c] = (p == -1 ? 0 : clvl[p] + 1);
    if (p != -1) ctree[p].push_back(c);
    for (int v : adj[c])
      if (!dead[v]) decompose(v, c);
    return c;
  }
  void build(int root = 0) {
    croot = decompose(root, -1);
  }
};