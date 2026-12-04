const int inf = int(1e17);
vector<int> SP(int source, const vector<vector<array<int, 2>>>& g) {
   int n = g.size();
   vector<int> dis(n, inf);
   
   priority_queue<array<int, 2>, vector<array<int, 2>>, greater<array<int, 2>>> pq;
   
   dis[source] = 0;
   pq.push({0, source});
   
   while (!pq.empty()) {
      int d = pq.top()[0]; 
      int u = pq.top()[1]; 
      pq.pop();

      if (d > dis[u]) continue;

      for (const auto& edge : g[u]) {
         int v = edge[0]; 
         int w = edge[1]; 
         
         if (dis[u] + w < dis[v]) {
            dis[v] = dis[u] + w;
            pq.push({dis[v], v});
         }
      }
   }
   
   return dis;
}
