const int N = 200005, LOGN = 19, log_N = 1e9;
vector<int>graph[N];
int par[N], sz[N], ans[N];
int cd_lvl[N], dist_to_anc[N][log_N];
bool removed[N];
void dfs_sz(int x, int p) {
  sz[x] = 1;
  for (int u : graph[x]) {
    if (u != p && !removed[u]) {
      dfs_sz(u, x);
      sz[x] += sz[u];
    }
  }
}
int dfs_centroid(int x, int p, int comp_sz) {
  for (int u : graph[x]) {
    if (u != p && !removed[u] && sz[u] > comp_sz / 2) {
      return dfs_centroid(u, x, comp_sz);
    }
  }
  return x;
}
void dfs_dist(int x, int p, int d, int lvl) {
  dist_to_anc[x][lvl] = d;
  for (int u : graph[x]) {
    if (u != p && !removed[u]) {
      dfs_dist(u, x, d + 1, lvl);
    }
  }
}
void decompose(int x, int p = -1, int lvl = 0) {
  dfs_sz(x, -1);
  int centroid = dfs_centroid(x, -1, sz[x]);
  removed[centroid] = true;
  cd_lvl[centroid] = lvl;
  par[centroid] = (p == -1) ? centroid : p;

  dfs_dist(centroid, -1, 0, lvl);
  for (int u : graph[centroid]) {
    if (!removed[u]) {
      decompose(u, centroid, lvl + 1);
    }
  }
}
int query(int node) {
  int x = node;
  int lvl = cd_lvl[node];
  int res = INF;
  while (true) {
    res = min(res, dist_to_anc[node][lvl] + ans[x]);
    if (x == par[x]) {break;}
    x = par[x];
    lvl--;
  }
  return res;
}
void update(int node) {
  int x = node;
  int lvl = cd_lvl[node];
  while (true) {
    ans[x] = min(ans[x], dist_to_anc[node][lvl]);
    if (x == par[x]) {break;}
    x = par[x];
    lvl--;
  }
}