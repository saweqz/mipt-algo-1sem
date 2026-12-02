#include <iostream>
#include <string>
#include <vector>
struct Heap {
  int sz = 0;
  std::vector<long long> a;
  std::vector<int> what_query_there;
  std::vector<int> where_this_query;
  Heap() : a(1), what_query_there(1) {}
  void Swap2(int v1, int v2) {
    where_this_query[what_query_there[v1]] = v2;
    where_this_query[what_query_there[v2]] = v1;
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
    where_this_query.push_back(0);
    a.push_back(x);
    what_query_there.push_back(id);
    sz++;
    where_this_query[id] = sz;
    ShiftUp(sz);
  }
  long long GetMin() {
    where_this_query.push_back(0);
    return a[1];
  }
  void ExtractMin() {
    where_this_query.push_back(0);
    Swap2(1, sz);
    a.pop_back();
    what_query_there.pop_back();
    sz--;
    if (sz > 0) {
      ShiftDown(1);
    }
  }
  void Decrease(int i, long long x) {
    where_this_query.push_back(0);
    int wh = where_this_query[i];
    a[wh] -= x;
    ShiftUp(wh);
  }
};
int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::cout.tie(nullptr);
  int q;
  std::cin >> q;
  Heap h;
  for (int we = 0; we < q; ++we) {
    std::string s;
    std::cin >> s;
    if (s == "insert") {
      long long x;
      std::cin >> x;
      h.Insert(x, we);
    } else if (s == "getMin") {
      std::cout << h.GetMin() << '\n';
    } else if (s == "extractMin") {
      h.ExtractMin();
    } else {
      long long i;
      long long x;
      std::cin >> i >> x;
      h.Decrease(i - 1, x);
    }
  }
}
