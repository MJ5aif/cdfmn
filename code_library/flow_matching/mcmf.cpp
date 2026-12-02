const int64_t inf = int(1e18);
struct MCF{
   struct Edge {
      int to, rev;
      int64_t cap, cost, flow = 0;
   };
 
   int n;
   vector<vector<Edge>> g;
   vector<int64_t> h, dis;
   vector<int> pv, pe;
 
   MCF(int _n = 0) {
      init(_n);
   }
 
   void init(int _n) {
      n = _n;
      g.assign(n, {});
      h.assign(n, 0);
      dis.assign(n, 0);
      pv.assign(n, 0);
      pe.assign(n, 0);
   }
 
   void add(int u, int v, int64_t cap, int64_t cost) {
      g[u].push_back({v, (int)g[v].size(), cap, cost});
      g[v].push_back({u, (int)g[u].size() - 1, 0, -cost});
   }
 
   array<int64_t, 2> flow(int s, int t, int64_t need = inf) {
      array<int, 2> res = {0, 0};
      fill(h.begin(), h.end(), 0LL);
 
      while (need > 0) {
         priority_queue<array<int64_t, 2>, vector<array<int64_t, 2>>, greater<array<int64_t, 2>>> pq;
         fill(dis.begin(), dis.end(), inf);
         dis[s] = 0;
         pq.push({0, s});
 
         while (!pq.empty()) {
            auto [d, v] = pq.top();
            pq.pop();
            if (dis[v] < d) continue;
 
            for (int i = 0; i < (int)g[v].size(); ++i) {
               Edge &e = g[v][i];
               if (e.cap > e.flow) {
                  int64_t nc = d + e.cost + h[v] - h[e.to];
                  if (dis[e.to] > nc) {
                     dis[e.to] = nc;
                     pv[e.to] = v;
                     pe[e.to] = i;
                     pq.push({nc, e.to});
                  }
               }
            }
         }
 
         if (dis[t] == inf)  break;
 
         for (int i = 0; i < n; ++i) {
            if (dis[i] < inf) {
               h[i] += dis[i];
            }
         }
 
         int64_t push = need;
         for (int v = t; v != s; v = pv[v]) {
            push = min(push, g[pv[v]][pe[v]].cap - g[pv[v]][pe[v]].flow);
         }
 
         need -= push;
         res[0] += push;
         res[1] += push * h[t];
 
         for (int v = t; v != s; v = pv[v]) {
            Edge &e = g[pv[v]][pe[v]];
            e.flow += push;
            g[e.to][e.rev].flow -= push;
         }
      }
      return res;
   }
};
