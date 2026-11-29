#include <iostream>
#include <set>
#include <vector>
int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::cout.tie(nullptr);
  int n;
  int q;
  std::cin >> n >> q;
  std::set<std::pair<int, int>> seg;
  std::set<std::tuple<int, int, int>> by_len;
  auto add = [&](int l, int r) -> void {
    seg.insert({l, r});
    by_len.insert({r - l + 1, -l, r});
  };
  auto del = [&](int l, int r) -> void {
    seg.erase({l, r});
    by_len.erase({r - l + 1, -l, r});
  };
  add(1, n);
  std::vector<std::pair<int, int>> where(q + 1, {-1, -1});
  for (int we = 1; we <= q; ++we) {
    int x;
    std::cin >> x;
    if (x < 0) {
      auto [l, r] = where[-x];
      if (l == -1) {
        continue;
      }
      std::pair<int, int> need = {l, l};
      auto it = seg.lower_bound(need);
      if (it != seg.end()) {
        auto [l2, r2] = *it;
        if (l2 == r + 1) {
          del(l2, r2);
          r = r2;
        }
      }
      it = seg.lower_bound(need);
      if (it != seg.begin()) {
        it--;
        auto [l2, r2] = *it;
        if (r2 + 1 == l) {
          del(l2, r2);
          l = l2;
        }
      }
      add(l, r);
    } else {
      if (by_len.empty()) {
        std::cout << "-1\n";
        continue;
      }
      auto [dl, l, r] = *by_len.rbegin();
      l = -l;
      if (dl >= x) {
        del(l, r);
        std::cout << l << '\n';
        where[we] = {l, l + x - 1};
        l += x;
        if (l <= r) {
          add(l, r);
        }
      } else {
        std::cout << "-1\n";
      }
    }
  }
}
