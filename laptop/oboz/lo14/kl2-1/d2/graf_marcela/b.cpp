#define _USE_MATH_DEFINES
#include <bits/stdc++.h>
using namespace std;

template <typename _T> inline void _DBG(const char *s, _T x) {
  cerr << s << " = " << x << "\n";
}
template <typename _T, typename... args>
void _DBG(const char *s, _T x, args... a) {
  while (*s != ',')
    cerr << *s++;
  cerr << " = " << x << ',';
  _DBG(s + 1, a...);
}

#define DBG(...) DBG(#__VA_ARGS, __VA_ARGS_)

vector<long long> p;
vector<long long> m;

long long result;
long long f(long long x) { return p[x] = (p[x] == x ? x : f(p[x])); }
void u(long long a, long long b) {
  a = f(a);
  b = f(b);
  result += (m[b] + m[a]);
  m[b] = max(m[b], m[a]);
  // DBG(m[a] + m[b]);
  p[b] = a;
}

bool cmp(pair<long long, long long> &p1, pair<long long, long long> &p2) {
  if (m[p1.first] > m[p1.second]) {
    swap(p1.first, p1.second);
  }
  if (m[p2.first] > m[p2.second]) {
    swap(p2.first, p2.second);
  }
  if (m[p1.first] < m[p2.first]) {
    return true;
  }
  // if (m[p1.first] == m[p2.first]) {
  //   if (m[p1.second] < m[p2.second]) {
  //     return true;
  //   }
  // }
  return false;
}

int main() {
  std::ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  long long n;
  cin >> n;

  p.resize(n);
  m.resize(n);
  for (auto &elem : m) {
    cin >> elem;
  }

  for (long long i = 0; i < n; i++) {
    p[i] = i;
  }

  vector<pair<long long, long long>> edges(n - 1);
  for (long long i = 0; i < n - 1; i++) {
    long long x, y;
    cin >> x >> y;
    edges[i] = {x - 1, y - 1};
  }
  // for (auto &e : edges) {
  //   cin >> e.first >> e.second;
  // }

  sort(edges.begin(), edges.end(), cmp);
  // cout << "\n";
  for (auto elem : edges) {
    // cout << elem.first + 1 << " " << elem.second + 1 << "\n";
    u(elem.second, elem.first);
  }

  cout << result;

  return 0;
}