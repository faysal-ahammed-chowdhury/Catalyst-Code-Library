void compute(int grpNo, int l, int r, int optL, int optR) {
  if (l > r) {return;}
  int mid = (l + r) / 2;
  int ans = LLMax;
  int BestI = optL;
  int limit = min(mid - 1, optR);
  for (int i = optL; i <= limit; i++) {
    _range(i + 1, mid);
    int temp = dp[(grpNo & 1) ^ 1][i] + range_cost;
    if (temp < ans) {
      ans = temp; BestI = i;
    }
  }
  dp[grpNo & 1][mid] = ans;
  compute(grpNo, l, mid - 1, optL, BestI);
  compute(grpNo, mid + 1, r, BestI, optR);
}
//main
int n, k;  cin >> n >> k;
for (int i = 1; i <= n; i++) {cin >> arr[i];}
for (int i = 1; i <= n; i++) {
  _range(1, i);
  dp[1][i] = range_cost;
}
for (int z = 2; z <= k; z++) {
  compute(z, 1, n, 1, n);
}
cout << dp[k & 1][n] << endl;

