#include <bits/stdc++.h>
using namespace std;

bool query(int l, int r, int x) {
  cout << "? " << l << " " << r << " " << x << endl;

  bool ans;
  cin >> ans;

  return ans;
}
vector<int> solve(int n) {
  vector<int> V(n);
  iota(V.begin(), V.end(), 1);
  if (query(1, 2, 3))
    swap(V[0], V[2]);
  return V;
}

int main() {
  int n;
  cin >> n;

  vector<int> ans = solve(n);
  cout << "! ";
  for (auto i : ans) {
    cout << i << " ";
  }
  cout << endl;
}
