#include <algorithm>
#include <climits>
#include <iostream>
#include <string>
#include <tuple>
#include <utility>
#include <vector>
struct Fenv {
  std::vector<long long> s;
  Fenv(int sz) : s(sz + 1) {}
  void Upd(int i, long long x) {
    for (; i < (int)(s.size()); i += i & (-i)) {
      s[i] += x;
    }
  }
  long long Pref(int r) {
    long long ans = 0;
    for (; r > 0; r -= r & (-r)) {
      ans += s[r];
    }
    return ans;
  }
  long long G(int l, int r) {
    // 0 ind [l, r]
    return Pref(r + 1) - Pref(l);
  }
};
int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::cout.tie(nullptr);
  int n;
  std::cin >> n;
  std::vector<std::tuple<int, int, int>> a(n);
  std::vector<int> alx;
  std::vector<int> aly;
  alx.push_back(-1);
  aly.push_back(-1);
  for (auto& [x, y, w] : a) {
    std::cin >> x >> y >> w;
    alx.push_back(x);
    aly.push_back(y);
  }
  std::sort(alx.begin(), alx.end());
  alx.erase(std::unique(alx.begin(), alx.end()), alx.end());

  std::sort(aly.begin(), aly.end());
  aly.erase(std::unique(aly.begin(), aly.end()), aly.end());
  int m = (int)(alx.size());
  std::vector<std::vector<std::pair<int, int>>> by_int(m + 1);
  std::vector<std::vector<std::tuple<int, int, int>>> by_x(m + 1);
  for (auto& [x, y, w] : a) {
    x = std::lower_bound(alx.begin(), alx.end(), x) - alx.begin();
    y = std::lower_bound(aly.begin(), aly.end(), y) - aly.begin();
    by_x[x].emplace_back(x, y, w);
  }
  std::vector<Fenv> go;
  Fenv t(1);
  go.push_back(t);
  for (int i = 1; i < m; ++i) {
    int r = i;
    int l = i - (i & (-i)) + 1;
    //  [l, r]
    int cnt = 0;
    for (int j = l; j <= r; ++j) {
      for (auto [x, y, w] : by_x[j]) {
        cnt++;
        by_int[i].emplace_back(y, w);
      }
    }
    std::sort(by_int[i].begin(), by_int[i].end());
    Fenv temp(cnt);
    for (int j = 0; j < (int)(by_int[i].size()); ++j) {
      temp.Upd(j + 1, by_int[i][j].second);
    }
    go.push_back(std::move(temp));
  }
  int q;
  std::cin >> q;
  while (q-- > 0) {
    std::string s;
    std::cin >> s;
    if (s == "get") {
      int a2;
      int b;
      std::cin >> a2 >> b;
      long long answer = 0;
      int px = std::upper_bound(alx.begin(), alx.end(), a2) - alx.begin() - 1;
      int py = std::upper_bound(aly.begin(), aly.end(), b) - aly.begin() - 1;
      for (int v = px; v > 0; v -= v & (-v)) {
        int cntb = std::upper_bound(by_int[v].begin(), by_int[v].end(),
                                    std::make_pair(py, INT_MAX)) -
                   by_int[v].begin();
        answer += go[v].Pref(cntb);
      }
      std::cout << answer << '\n';
    } else {
      int idx;
      int w;
      std::cin >> idx >> w;
      auto& [px, py, cw] = a[idx - 1];
      long long d = (long long)w - cw;
      cw = w;
      for (int v = px; v < m; v += v & (-v)) {
        int pos = std::lower_bound(by_int[v].begin(), by_int[v].end(),
                                   std::make_pair(py, -1)) -
                  by_int[v].begin() + 1;
        go[v].Upd(pos, d);
      }
    }
  }
}
