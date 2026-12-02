const int MAXN = 10055, MAXM = 1200005, INF = 1e9;
int head[MAXN], edge_cnt;
int to_node[MAXM], cap[MAXM], flow[MAXM], nxt[MAXM];
int d[MAXN], ptr[MAXN];
int q_bfs[MAXN];
void init_graph(int nn) {
  edge_cnt = 0;
  for (int i = 0; i <= nn; i++) {
    head[i] = -1;
  }
}
void addEdge(int u, int v, int c) {
  to_node[edge_cnt] = v;
  cap[edge_cnt] = c;
  flow[edge_cnt] = 0;
  nxt[edge_cnt] = head[u];
  head[u] = edge_cnt++;
  to_node[edge_cnt] = u;
  cap[edge_cnt] = 0;
  flow[edge_cnt] = 0;
  nxt[edge_cnt] = head[v];
  head[v] = edge_cnt++;
}
bool bfs(int s, int t, int nn) {
  for (int i = 0; i <= nn; i++)d[i] = -1;
  d[s] = 0;
  int q_head = 0, q_tail = 0;
  q_bfs[q_tail++] = s;
  while (q_head < q_tail) {
    int u = q_bfs[q_head++];
    for (int e = head[u]; e != -1; e = nxt[e]) {
      int v = to_node[e];
      if (d[v] == -1 && cap[e] - flow[e] > 0) {
        d[v] = d[u] + 1;
        q_bfs[q_tail++] = v;
      }
    }
  }
  return d[t] != -1;
}
int dfs(int u, int t, int push) {
  if (push == 0 || u == t)return push;
  int pushed_out = 0;
  for (int& e = ptr[u]; e != -1; e = nxt[e]) {
    int v = to_node[e];
    if (d[v] != d[u] + 1 || cap[e] - flow[e] == 0) continue;
    int tr = dfs(v, t, min(push - pushed_out, cap[e] - flow[e]));
    if (tr == 0) continue;
    flow[e] += tr;
    flow[e ^ 1] -= tr;
    pushed_out += tr;
    if (pushed_out == push)break;
  }
  return pushed_out;
}
int dinic(int s, int t, int nn) {
  int max_flow = 0;
  while (bfs(s, t, nn)) {
    for (int i = 0; i <= nn; i++)ptr[i] = head[i];
    while (int pushed = dfs(s, t, INF)) {
      max_flow += pushed;
    }
  }
  return max_flow;
}
bool augment_one(int s, int t, int nn) {
  visit_id++;
  int q_head = 0, q_tail = 0;
  q_bfs[q_tail++] = s;
  vis[s] = visit_id;
  parE[s] = -2;
  bool found = false;
  while (q_head < q_tail) {
    int u = q_bfs[q_head++];
    for (int e = head[u]; e != -1; e = nxt[e]) {
      int v = to_node[e];
      if (vis[v] != visit_id && cap[e] - flow[e] > 0) {
        vis[v] = visit_id;
        parE[v] = e;
        q_bfs[q_tail++] = v;
        if (v == t) {
          found = true;
          break;
        }
      }
    }
    if (found) break;
  }
  if (!found) return false;
  int curr = t;
  while (curr != s) {
    int e = parE[curr];
    flow[e] += 1;
    flow[e ^ 1] -= 1;
    curr = to_node[e ^ 1];
  }
  return true;
}
void print_edges(int nn) {
  cout << "Edges (From -> To : Flow / Capacity)\n";
  cout << "------------------------------------\n";
  for (int u = 0; u <= nn; u++) {
    for (int e = head[u]; e != -1; e = nxt[e]) {
      if (e % 2 == 0) {
        int v = to_node[e];
        cout << u << " -> " << v << " : "
             << flow[e] << " / " << cap[e] << "\n";
      }
    }
  }
}
// clear + intitalize: init_graph(totalnode + 1);
// Edge:               addEdge(source, z, food);
// int ANS = dinic(source, sink, totalnode + 1);
// if (flow[e] == 0) {
//   cap[e] = 0;
//   ans[i][j] = '0';
// }
// else {
//   flow[e] = 0;
//   flow[e ^ 1] = 0;
//   cap[e] = 0;
//   if (augment_one(i, m + j, T)) {
//     ans[i][j] = '0';
//   }
//   else {
//     flow[e] = 1;
//     flow[e ^ 1] = -1;
//     cap[e] = 1;
//     cap[e ^ 1] = -1;
//     ans[i][j] = '1';
//   }
// }