#include <iostream>
#include <vector>
struct Heap {
  int sz = 0;
  std::vector<long long> a;
  std::vector<int> what_query_there;
  Heap() : a(1), what_query_there(1) {}
  void Swap2(int v1, int v2) {
    std::swap(a[v1], a[v2]);
    std::swap(what_query_there[v1], what_query_there[v2]);
  }
  void ShiftUp(int v) {
    while (v > 1 && a[v] < a[v / 2]) {
      Swap2(v, v / 2);
      v >>= 1;
    }
  }
  void ShiftDown(int v) {
    while (true) {
      int m = v;
      if (v * 2 <= sz && a[v * 2] < a[v]) {
        m = v * 2;
      }
      if (v * 2 + 1 <= sz && a[v * 2 + 1] < a[m]) {
        m = v * 2 + 1;
      }
      if (m == v) {
        return;
      }
      Swap2(v, m);
      v = m;
    }
  }
  void Insert(long long x, int id) {
    a.push_back(x);
    what_query_there.push_back(id);
    sz++;
    ShiftUp(sz);
  }
  long long GetMin() { return a[1]; }
  void ExtractMin() {
    Swap2(1, sz);
    a.pop_back();
    what_query_there.pop_back();
    sz--;
    if (sz > 0) {
      ShiftDown(1);
    }
  }
  void Clear() {
    a = {0};
    what_query_there = {0};
    sz = 0;
  }
  void NotAlive(std::vector<int>& alive) {
    while (sz > 0) {
      if (alive[what_query_there[1]] == 0) {
        ExtractMin();
      } else {
        break;
      }
    }
  }
};
int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::cout.tie(nullptr);
  int q;
  std::cin >> q;
  Heap hmi;  // x
  Heap hma;  //-x
  int cnt = 0;
  std::vector<int> alive(q, 1);
  for (int we = 0; we < q; ++we) {
    int ty;
    std::cin >> ty;
    if (ty == 0) {
      long long x;
      std::cin >> x;
      hmi.Insert(x, we);
      hma.Insert(-x, we);
      cnt++;
      std::cout << "ok\n";
    } else if (ty == 1) {
      hmi.NotAlive(alive);
      if (hmi.sz == 0) {
        std::cout << "error\n";
      } else {
        std::cout << hmi.GetMin() << '\n';
        int t = hmi.what_query_there[1];
        cnt -= alive[t];
        alive[t] = 0;
        hmi.NotAlive(alive);
      }
    } else if (ty == 2) {
      hmi.NotAlive(alive);
      if (hmi.sz == 0) {
        std::cout << "error\n";
      } else {
        std::cout << hmi.GetMin() << '\n';
      }
    } else if (ty == 3) {
      hma.NotAlive(alive);
      if (hma.sz == 0) {
        std::cout << "error\n";
      } else {
        std::cout << -hma.GetMin() << '\n';
        int t = hma.what_query_there[1];
        cnt -= alive[t];
        alive[t] = 0;
        hma.NotAlive(alive);
      }
    } else if (ty == 4) {  //!!
      hma.NotAlive(alive);
      if (hma.sz == 0) {
        std::cout << "error\n";
      } else {
        std::cout << -hma.GetMin() << '\n';
      }
    } else if (ty == 5) {
      std::cout << cnt << '\n';
    } else {
      hma.Clear();
      hmi.Clear();
      cnt = 0;
      std::cout << "ok\n";
    }
  }
}
