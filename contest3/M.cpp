#include <cassert>
#include <iostream>
#include <limits>
#include <list>
#include <stack>
#include <vector>
const int cLog = 21;
struct Heap {
  std::vector<int> temp;
  int nodes = 0;
  std::vector<int> key;
  std::vector<int> deg;
  std::vector<int> id;
  std::vector<int> par;
  std::vector<int> child;  // first(0 is nothing)
  std::vector<int> sib;    // std::next child
  std::vector<std::vector<int>> root;
  std::vector<int> mi;       // id na mi?
  std::vector<int> where;    // in what heap v
  std::vector<int> id_to_v;  // in what id like key deg ets
  Heap(int n, int q)
      : temp(cLog),
        key(q + 2),
        deg(q + 2),
        id(q + 2),
        par(q + 2),
        child(q + 2),
        sib(q + 2),
        root(n + 1, std::vector<int>(cLog + 1)),
        mi(n + 1),
        where(q + 2),
        id_to_v(q + 2) {}
  bool Less(int f, int s) {  // f better s ?
    return (key[f] < key[s]) || (key[f] == key[s] && id[f] < id[s]);
  }
  int Link(int y, int z) {
    if (Less(z, y)) {
      std::swap(y, z);
    }
    par[z] = y;
    sib[z] = child[y];
    child[y] = z;
    deg[y]++;
    return y;
  }
  void Merge(int v, std::vector<int>& t) {
    int pr = -1;
    for (int k = 0; k < cLog; k++) {
      int al[3];
      int cnt = 0;
      if (root[v][k] != 0) {
        al[cnt++] = root[v][k];
      }
      if (t[k] != 0) {
        al[cnt++] = t[k];
      }
      if (pr != -1) {
        al[cnt++] = pr;
        pr = -1;
      }
      if (cnt == 3) {
        root[v][k] = al[2];
        pr = Link(al[0], al[1]);
      } else if (cnt == 2) {
        root[v][k] = 0;
        pr = Link(al[0], al[1]);
      } else if (cnt == 1) {
        root[v][k] = al[0];
      } else {
        root[v][k] = 0;
      }
    }
    mi[v] = 0;
    for (int k = 0; k < cLog; k++) {
      if (root[v][k] != 0) {
        par[root[v][k]] = 0;
        where[root[v][k]] = v;
        if (mi[v] == 0 || Less(root[v][k], mi[v])) {
          mi[v] = root[v][k];
        }
      }
    }
  }
  void Insert(int he, int x, int index) {
    nodes++;
    int cu = nodes;
    key[cu] = x;
    id[cu] = index;
    deg[cu] = 0;
    par[cu] = child[cu] = sib[cu] = 0;
    id_to_v[index] = cu;
    for (int i = 0; i < cLog; i++) {
      temp[i] = 0;
    }
    temp[0] = cu;
    Merge(he, temp);
  }
  int Getmi(int a) { return key[mi[a]]; }
  void RemoveRoot(int h, int cu) {
    root[h][deg[cu]] = 0;
    for (int i = 0; i < cLog; i++) {
      temp[i] = 0;
    }
    int t = child[cu];
    while (t != 0) {
      temp[deg[t]] = t;
      t = sib[t];
    }
    Merge(h, temp);
  }
  void ExtractMin(int a) { RemoveRoot(a, mi[a]); }
  void MergeHeaps(int a, int b) {
    if (a == b) {
      return;
    }
    Merge(b, root[a]);
    for (int i = 0; i < cLog; i++) {
      root[a][i] = 0;
    }
    mi[a] = 0;
  }
  int Erase(int index) {
    int v = id_to_v[index];
    while (par[v] != 0) {
      int pr = par[v];
      std::swap(key[v], key[pr]);
      std::swap(id[v], id[pr]);
      id_to_v[id[v]] = v;
      id_to_v[id[pr]] = pr;
      v = pr;
    }
    RemoveRoot(where[v], v);
    return where[v];
  }
  void Assign(int index, int x) {
    int h = Erase(index);
    Insert(h, x, index);
  }
};
int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::cout.tie(nullptr);
  int n;
  int q;
  std::cin >> n >> q;
  Heap h(n, q);
  int cnt = 0;
  for (int we = 1; we <= q; we++) {
    int ty;
    std::cin >> ty;
    if (ty == 0) {
      int a;
      int x;
      std::cin >> a >> x;
      h.Insert(a, x, ++cnt);
    } else if (ty == 1) {
      int a;
      int b;
      std::cin >> a >> b;
      h.MergeHeaps(a, b);
    } else if (ty == 2) {
      int i;
      std::cin >> i;
      h.Erase(i);
    } else if (ty == 3) {
      int i;
      int x;
      std::cin >> i >> x;
      h.Assign(i, x);
    } else if (ty == 4) {
      int a;
      std::cin >> a;
      std::cout << h.Getmi(a) << '\n';
    } else {
      int a;
      std::cin >> a;
      h.ExtractMin(a);
    }
  }
}
