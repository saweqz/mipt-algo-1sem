#include <climits>
#include <iostream>
#include <vector>

std::vector<int> a;
std::vector<std::vector<int>>
    sparse;  // sparse[k][i] = индекс минимума на [i, i + 2^k)
std::vector<int> lg;

int BetterIdx(int i, int j) { return a[i] <= a[j] ? i : j; }

// индекс минимума на [l, r], границы включительно, l <= r
int MinIdx(int l, int r) {
  int k = lg[r - l + 1];
  return BetterIdx(sparse[k][l], sparse[k][r - (1 << k) + 1]);
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);
  int n;
  int q;
  std::cin >> n >> q;
  a.resize(n);
  for (auto& x : a) {
    std::cin >> x;
  }
  lg.assign(n + 1, 0);
  for (int i = 2; i <= n; i++) {
    lg[i] = lg[i / 2] + 1;
  }
  int levels = lg[n] + 1;
  sparse.assign(levels, std::vector<int>(n));
  for (int i = 0; i < n; i++) {
    sparse[0][i] = i;
  }
  for (int k = 1; k < levels; k++) {
    for (int i = 0; i + (1 << k) <= n; i++) {
      sparse[k][i] =
          BetterIdx(sparse[k - 1][i], sparse[k - 1][i + (1 << (k - 1))]);
    }
  }
  while (q-- > 0) {
    int l;
    int r;
    std::cin >> l >> r;
    l--;
    r--;
    int p = MinIdx(l, r);
    int ans = INT_MAX;
    if (p > l) {
      ans = std::min(ans, a[MinIdx(l, p - 1)]);
    }
    if (p < r) {
      ans = std::min(ans, a[MinIdx(p + 1, r)]);
    }
    std::cout << ans << '\n';
  }
  return 0;
}
