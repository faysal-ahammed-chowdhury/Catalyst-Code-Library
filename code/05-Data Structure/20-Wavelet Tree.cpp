struct wavelet_tree { /// 1-indexed
  int low, high;
  wavelet_tree *lft = NULL, *rgt = NULL;
  int *pref = NULL;
  long long *sum = NULL;
  wavelet_tree(int *l, int *r, int _low, int _high) : low(_low), high(_high) {
    if (l >= r) return;
    low = *l, high = *l;
    for (int *i = l + 1; i != r; i++) {
      if (*i < low) low = *i;
      if (*i > high) high = *i;
    }
    if (low >= high) return; // Leaf node: all elements in [l, r) are equal
    int n = r - l;
    pref = new int[n + 1];
    sum = new long long[n + 1];
    pref[0] = 0;
    sum[0] = 0;
    int mid = low + ((high - low) >> 1), cnt = 1;
    for (int *i = l; i != r; i++, cnt++) {
      pref[cnt] = pref[cnt - 1] + ((*i) <= mid);
      sum[cnt] = sum[cnt - 1] + (*i);
    }
    int *pivot = stable_partition(l, r, [&](int x) { return x <= mid; });
    lft = new wavelet_tree(l, pivot, low, mid);
    rgt = new wavelet_tree(pivot, r, mid + 1, high);
  }
  // O(1) helper: sum of elements in [l, r] that were routed to lft (indices [lb+1, rb])
  inline long long getLeftSum(int lb, int rb) const {
    if (lb >= rb) return 0;
    if (lft->low == lft->high) return 1LL * (rb - lb) * lft->low;
    return lft->sum[rb] - lft->sum[lb];
  }
  void swapAdjacent(int ind) { /// Swaps the elements at index 'ind' and 'ind+1'
    if (low == high) return;
    int firstBit = pref[ind] - pref[ind - 1];
    sum[ind] = sum[ind - 1] + sum[ind + 1] - sum[ind];
    if (firstBit == (pref[ind + 1] - pref[ind])) {
      if (firstBit) lft->swapAdjacent(pref[ind]);
      else rgt->swapAdjacent(ind - pref[ind]);
    } else {
      if (firstBit) pref[ind]--;
      else pref[ind]++;
    }
  }
  int Count(int l, int r, int k) { /// Count occurrences of 'k' in range [l,r]
    if (l > r || high < k || low > k) return 0;
    if (low == high) return r - l + 1;
    int mid = low + ((high - low) >> 1);
    int lb = pref[l - 1], rb = pref[r];
    if (k <= mid) return lft->Count(lb + 1, rb, k);
    return rgt->Count(l - lb, r - rb, k);
  }
  int kth(int l, int r, int k) { /// Returns the k-th smallest element in range [l,r]
    if (l > r) return 0;
    if (low == high) return low;
    int lb = pref[l - 1], rb = pref[r];
    int lftCount = rb - lb;
    if (lftCount >= k) return lft->kth(lb + 1, rb, k);
    return rgt->kth(l - lb, r - rb, k - lftCount);
  }
  int LTE(int l, int r, int k) { /// Returns count of elements <= 'k' in range [l,r]
    if (l > r || low > k) return 0;
    if (high <= k) return r - l + 1;
    int mid = low + ((high - low) >> 1);
    int lb = pref[l - 1], rb = pref[r];
    if (k <= mid) return lft->LTE(lb + 1, rb, k);
    return (rb - lb) + rgt->LTE(l - lb, r - rb, k);
  }
  long long sumQuery(int l, int r, int k) { /// Returns sum of elements < 'k' in range [l,r]
    if (l > r || low >= k) return 0;
    if (low == high) return 1LL * (r - l + 1) * low;
    if (high < k) return sum[r] - sum[l - 1];
    int mid = low + ((high - low) >> 1);
    int lb = pref[l - 1], rb = pref[r];
    if (k <= mid + 1) return lft->sumQuery(lb + 1, rb, k);
    return getLeftSum(lb, rb) + rgt->sumQuery(l - lb, r - rb, k);
  }
  long long kth_smallest_sum(int l, int r, int k) { /// Sum of first 'k' smallest elements in [l,r]
    if (k <= 0 || l > r) return 0;
    if (low == high) return 1LL * k * low;
    int lb = pref[l - 1], rb = pref[r];
    int cntLeft = rb - lb;
    if (k <= cntLeft) return lft->kth_smallest_sum(lb + 1, rb, k);
    return getLeftSum(lb, rb) + rgt->kth_smallest_sum(l - lb, r - rb, k - cntLeft);
  }
  ~wavelet_tree() {
    delete[] pref;
    delete[] sum;
    delete lft;
    delete rgt;
  }
};