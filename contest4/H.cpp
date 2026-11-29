#include <algorithm>
#include <iostream>
#include <vector>

using Ll = long long;
const int cInf = 2e9;

struct Segtree {
  // До которое поддерживает + на отрезке + количество минимум + минимум
  // мы должны количество x - last * на количество не пустых ( не 0 ) отрезков
  // Для этого из всего диста вычитаем кол-во нулей (кол-во минимумов == 0 на
  // всем отрезке)
  struct Nd {
    Ll mi;
    Ll cnmi;
    Ll add;
  };
  static Nd Merge(const Nd& a, const Nd& b) {
    Nd res;
    res.mi = std::min(a.mi, b.mi);
    res.cnmi = res.add = 0;
    if (a.mi == res.mi) {
      res.cnmi += a.cnmi;
    }
    if (b.mi == res.mi) {
      res.cnmi += b.cnmi;
    }
    return res;
  }
  static Nd Make(Ll x) {
    Nd res;
    res.mi = res.add = 0;
    res.cnmi = x;
    return res;
  }
  std::vector<Nd> t;
  Segtree(int sz) : t(4 * sz) {}
  void Build(int v, int l, int r, std::vector<Ll>& a) {
    if (l >= r) {
      return;
    }
    if (l + 1 == r) {
      t[v] = Make(a[l]);
      return;
    }
    int m = (l + r) / 2;
    Build(v * 2, l, m, a);
    Build(v * 2 + 1, m, r, a);
    t[v] = Merge(t[v * 2], t[v * 2 + 1]);
  }
  void Apply(int v, Ll x) {
    t[v].mi += x;
    t[v].add += x;
  }
  void Push(int v) {
    Apply(v * 2, t[v].add);
    Apply(v * 2 + 1, t[v].add);
    t[v].add = 0;
  }
  void Upd(int v, int nl, int nr, int ql, int qr, Ll x) {
    if (nl >= qr || nr <= ql) {
      return;
    }
    if (ql <= nl && nr <= qr) {
      Apply(v, x);
      return;
    }
    Push(v);
    int m = (nl + nr) / 2;
    Upd(v * 2, nl, m, ql, qr, x);
    Upd(v * 2 + 1, m, nr, ql, qr, x);
    t[v] = Merge(t[v * 2], t[v * 2 + 1]);
  }
  Nd mi = {cInf, 0, 0};
  Nd Get(int v, int nl, int nr, int ql, int qr) {
    if (nl >= qr || nr <= ql) {
      return mi;
    }
    if (ql <= nl && nr <= qr) {
      return t[v];
    }
    Push(v);
    int m = (nl + nr) / 2;
    return Merge(Get(v * 2, nl, m, ql, qr), Get(v * 2 + 1, m, nr, ql, qr));
  }
};

struct Event {
  int x;
  int y1;
  int y2;
  int type;
};

signed main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);
  int n;
  std::cin >> n;
  std::vector<std::tuple<int, int, int, int>> a(n);
  std::vector<int> ch;
  for (int i = 0; i < n; i++) {
    int x1;
    int y1;
    int x2;
    int y2;
    std::cin >> x1 >> y1 >> x2 >> y2;
    a[i] = {x1, y1, x2, y2};
    ch.push_back(y1);
    ch.push_back(y2);
  }
  std::sort(ch.begin(), ch.end());
  ch.erase(std::unique(ch.begin(), ch.end()), ch.end());
  // сжимаем y
  int m = ch.size() - 1;
  std::vector<Ll> cnt(m);
  for (int i = 0; i < m; i++) {
    cnt[i] = ch[i + 1] - ch[i];
  }
  // так как нам важно хранить разницу между Y, после сжатия строим до так
  // что бы изначально mi = 0, cntmi = yi - y(i-1) -> так мы получим корректные
  // корды
  std::vector<Event> ev;
  for (auto& [x1, y1, x2, y2] : a) {
    y1 = std::lower_bound(ch.begin(), ch.end(), y1) - ch.begin();
    y2 = std::lower_bound(ch.begin(), ch.end(), y2) - ch.begin();
    ev.emplace_back(x1, y1, y2, -1);
    ev.emplace_back(x2, y1, y2, 1);
  }
  std::sort(ev.begin(), ev.end(), [&](auto a, auto b) {
    if (a.x != b.x) {
      return a.x < b.x;
    }
    return a.type < b.type;
    // сперва новые потом закрываем
  });
  Segtree tree(m);
  tree.Build(1, 0, m, cnt);
  int dl = ch.back() - ch[0];
  int lastx = -cInf;
  Ll ans = 0;
  for (auto [x, y1, y2, type] : ev) {
    auto t = tree.Get(1, 0, m, 0, m);
    if (lastx != -cInf) {
      Ll cn = t.cnmi;
      if (t.mi != 0) {
        cn = 0;
        // если все не 0
      }
      ans += (dl - cn) * (x - lastx);
    }
    if (type == 1) {
      tree.Upd(1, 0, m, y1, y2, -1);
    }
    if (type == -1) {
      tree.Upd(1, 0, m, y1, y2, 1);
    }
    lastx = x;
  }
  std::cout << ans;
}
