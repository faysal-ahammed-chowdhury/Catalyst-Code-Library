const long long INF = 1LL << 61;
struct Dinic {
  struct edge {
    int to, rev;
    long long flow, w;
    int id;
  };
  int n, s, t, mxid;
  vector<int> d, done;
  vector<long long> flow_through;
  vector<vector<edge>> g;
  Dinic() {}
  Dinic(int _n) {
    n = _n + 10; mxid = 0;
    g.resize(n);
  }
  void AddEdge(int u, int v, long long w, int id = -1) {
    edge a = {v, (int)g[v].size(), 0, w, id};
    edge b = {u, (int)g[u].size(), 0, 0, -1}; // for bidirectional edges cap(b) = w
    g[u].emplace_back(a);
    g[v].emplace_back(b);
    mxid = max(mxid, id);
  }
  bool bfs() {
    d.assign(n, -1); d[s] = 0;
    queue<int>q; q.push(s);
    while (!q.empty()) {
      int u = q.front(); q.pop();
      for (auto &e : g[u]) {
        int v = e.to;
        if (d[v] == -1 && e.flow < e.w) {
          d[v] = d[u] + 1;
          q.push(v);
        }
      }
    }
    return d[t] != -1;
  }
  long long dfs(int u, long long flow) {
    if (u == t || flow == 0) return flow;
    long long pushed = 0;
    for (int &i = done[u]; i < (int)g[u].size(); i++) {
      edge &e = g[u][i];
      if (e.w <= e.flow) continue;
      int v = e.to;
      if (d[v] == d[u] + 1) {
        long long nw = dfs(v, min(flow - pushed, e.w - e.flow));
        if (nw > 0) {
          e.flow += nw;
          g[v][e.rev].flow -= nw;
          pushed += nw;
          if (pushed == flow)break;
        }
      }
    }
    return pushed;
  }
  long long max_flow(int _s, int _t) {
    s = _s; t = _t;
    long long flow = 0;
    while (bfs()) {
      done.assign(n, 0);
      while (long long nw = dfs(s, INF)) flow += nw;
    }
    flow_through.assign(mxid + 10, 0);
    for (int i = 0; i < n; i++)
      for (auto &e : g[i])
        if (e.id >= 0) flow_through[e.id] = e.flow;
    return flow;
  }
};
struct LR_Flow {
  Dinic F;
  int n, s, t, mxid;
  struct edge {
    int u, v;
    long long l, r;
    int id;
  };
  vector<edge> edges;
  LR_Flow() {mxid = -1;}
  LR_Flow(int _n) {
    n = _n + 10; s = n - 2, t = n - 1;
    mxid = -1;
    edges.clear();
  }
  void AddEdge(int u, int v, long long l, long long r, int id = -1) {
    assert(0 <= l && l <= r);
    edges.push_back({u, v, l, r, id});
    mxid = max(mxid, id);
  }
  bool feasible(int _s = -1, int _t = -1, long long L = -1, long long R = -1) {
    if (L != -1) edges.push_back({_t, _s, L, R, -2}); // Dummy id -2
    F = Dinic(n);
    long long target = 0;
    for (auto &e : edges) {
      int u = e.u, v = e.v, id = e.id;
      long long l = e.l, r = e.r;
      if (l > 0) {
        F.AddEdge(s, v, l);
        F.AddEdge(u, t, l);
        target += l;
      }
      F.AddEdge(u, v, r - l, id);
    }
    if (L != -1) edges.pop_back();
    return F.max_flow(s, t) == target;
  }

  long long max_flow(int _s, int _t) { //-1 means flow is not feasible
    if (!feasible(_s, _t, 0, INF)) return -1;
    long long ans = 0;
    for (auto &e : F.g[_t]) {
      if (e.id == -2) {
        ans = e.flow;
        e.w = e.flow = 0;
        F.g[e.to][e.rev].w = F.g[e.to][e.rev].flow = 0;
        break;
      }
    }
    return ans + F.max_flow(_s, _t);
    //return ans - F.max_flow(_t, _s); //for min
  }
  vector<long long>get_valid_flow(int _s = -1, int _t = -1) { //for circular dont mention s,t
    bool ok = (_s != -1 && _t != -1) ? feasible(_s, _t, 0, INF) : feasible();
    if (!ok) return {};
    vector<long long>res(mxid + 1, 0);
    for (auto &e : edges) {
      if (e.id >= 0) {
        res[e.id] = e.l + F.flow_through[e.id];
      }
    }
    return res;
  }
};
///////solution
int n, m;    cin >> n >> m;
LR_Flow mr_warlock(n + 1);
for (int i = 1; i <= m; i++) {
  int u, v, l, h;    cin >> u >> v >> l >> h;
  ans[i] = l;
  mr_warlock.AddEdge(u, v, l, h, i);
}
bool ok = mr_warlock.min_flow(s, t);
if (ok == -1) {NO; return;}
for (int i = 1; i <= m; i++) {
  ans[i] += mr_warlock.F.flow_through[i];
}
YES;
for (int i = 1; i <= m; i++) {
  cout << ans[i] << endl;
}