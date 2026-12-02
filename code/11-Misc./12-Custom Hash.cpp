struct custom_hash {
  static uint64_t splitmix64(uint64_t x) {
    x += 0x9e3779b97f4a7c15;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
    x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
    return x ^ (x >> 31);
  }
  size_t operator()(uint64_t x) const {
    static const uint64_t R =
        chrono::steady_clock::now().time_since_epoch().count();
    return splitmix64(x + R);
  }
  template <class T, class U>
  size_t operator()(const pair<T, U>& p) const {
    uint64_t h1 = (*this)(p.first), h2 = (*this)(p.second);
    return splitmix64(h1 ^ (h2 + 0x9e3779b97f4a7c15 + (h1 << 6) + (h1 >> 2)));
  }
};