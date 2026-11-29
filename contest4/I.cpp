#include <iostream>
const int cN = 1e5;
int a[cN];
__attribute__((target("avx2"))) int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::cout.tie(nullptr);
  int n;
  int q;
  std::cin >> n >> q;
  for (int i = 0; i < n; ++i) {
    std::cin >> a[i];
  }
  for (int we = 0; we < q; ++we) {
    int l;
    int r;
    int x;
    int y;
    std::cin >> l >> r >> x >> y;
    unsigned d = static_cast<unsigned>(y - x);
    int cnt = 0;
    if (r - l + 1 <= n - (r - l + 1)) {
      for (int j = l - 1; j < r; ++j) {
        cnt += (static_cast<unsigned>(a[j] - x) <= d) ? 1 : 0;
      }
      std::cout << cnt << '\n';
    } else {
      for (int j = 0; j < l - 1; ++j) {
        cnt += (static_cast<unsigned>(a[j] - x) <= d) ? 1 : 0;
      }
      for (int j = r; j < n; ++j) {
        cnt += (static_cast<unsigned>(a[j] - x) <= d) ? 1 : 0;
      }
      std::cout << y - x + 1 - cnt << '\n';
    }
  }
}
