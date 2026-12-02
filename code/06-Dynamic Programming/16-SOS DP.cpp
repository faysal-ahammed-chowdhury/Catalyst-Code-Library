// number of subsets whose bitwise-and is 0<=x<MAX
const int MAX = (1 << 18), K = 18;
int n, cnt[MAX], f[MAX]; // f[x] contains the ans for x
int dp[2][MAX];
int Mod(int x) {
  x %= 2;
  if (x < 0) x += 2;
  return x;
}
int32_t main() {
  cin >> n;
  for (int i = 1; i <= n; i++) {
    int x; cin >> x;
    cnt[x]++;
  }
  for (int bit = 0; bit <= K; bit++) {
    for (int mask = 0; mask < MAX; mask++) {
      if (bit == 0) {
        dp[Mod(bit)][mask] = cnt[mask];
        continue;
      }
      int &ans = dp[Mod(bit)][mask];
      ans = dp[Mod(bit - 1)][mask];
      if (!CHECK(mask, bit - 1)) {
        int y = mask;
        SET(y, bit - 1);
        ans += dp[Mod(bit - 1)][y];
        ans %= mod;
      }
      if (bit == K) {
        f[mask] =  power(2, ans, mod) - 1;
        if (f[mask] < 0) f[mask] += mod;
      }
    }
  }
  for (int bit = 0; bit < K; bit++) {
    for (int mask = 0; mask < MAX; mask++) {
      if (!(mask & (1 << bit))) {
        f[mask] -= f[mask | (1 << bit)];
        if (f[mask] < 0) f[mask] += mod;
      }
    }
  }
}