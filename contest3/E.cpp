#include <deque>
#include <iostream>
#include <string>

void Rebalance(std::deque<int>& left, std::deque<int>& right) {
  if (right.size() > left.size()) {
    left.push_back(right.front());
    right.pop_front();
  }
  if (left.size() > right.size() + 1) {
    right.push_front(left.back());
    left.pop_back();
  }
}

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  int n;
  std::cin >> n;
  std::deque<int> left;
  std::deque<int> right;
  for (int i = 0; i < n; i++) {
    std::string s;
    std::cin >> s;
    if (s == "+") {
      int x;
      std::cin >> x;
      right.push_back(x);
      Rebalance(left, right);
    } else if (s == "*") {
      int x;
      std::cin >> x;
      right.push_front(x);
      Rebalance(left, right);
    } else {
      std::cout << left.front() << "\n";
      left.pop_front();
      Rebalance(left, right);
    }
  }
}
