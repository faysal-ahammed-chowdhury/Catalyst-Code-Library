vector<pair<int, int>>g[N]; //edge,id
int in[N], low[N], Timer = 1;
int dfs(int u, int ID = -1) {
  in[u] = low[u] = ++Timer;
  int ans = 0;
  for (auto [v, id] : g[u]) {
    if (ID == id) {continue;}
    if (in[v] == 0) {
      int res = dfs(v, id);
      low[u] = min(low[u], low[v]);
      if (low[v] > in[u]) {ans ^= (1 + res) ^ 1;} //bridge
      else {ans ^= res;} //non bridge
    }
    else {low[u] = min(low[u], in[v]);}
  }
  for (auto [v, id] : g[u]) {
    if (id != ID && in[u] <= in[v]) {ans ^= 1;}
  }
  return ans;
}
/*
  X no of edge from u->v;
  x==1   -> connect 1 time
  x=even -> connect 2 times
  x=odd  -> connect 3 times
*/