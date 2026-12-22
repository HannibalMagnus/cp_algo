#include <algorithm>
#include <assert.h>
#include <iostream>
#include <queue>
#include <unordered_map>
#include <vector>
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/trie_policy.hpp>
// using namespace __gnu_pbds

using namespace std;

template <class A, class B>
ostream &operator<<(ostream &o, const pair<A, B> &p) {
  return o << '(' << p.first << ", " << p.second << ')';
}
template <class T>
auto operator<<(ostream &o, const T &x) -> decltype(x.end(), o) {
  o << '{';
  int i = 0;
  for (const auto &e : x) {
    o << (", ") + 2 * !i++ << e;
  }
  return o << '}';
}
//#define DEBUG
#ifdef DEBUG
#define fastio()
#define debug(x...)                                                            \
  cerr << "[" #x "]: ", [](auto... $) { ((cerr << $ << "; "), ...); }(x),      \
      cerr << '\n'
#define asrt(x)                                                                \
  if (!(x)) {                                                                  \
    cerr << "Check failed: " << #x << " in line " << LINE << endl;           \
    exit(1);                                                                   \
  }
#else
#define fastio()                                                               \
  ios_base::sync_with_stdio(0);                                                \
  cin.tie(0);
#define debug(...)
#define asrt(x)
#endif
#define pii pair<int, int>
#define inf 2'000'000'000
#define llinf 8'000'000'000'000'000'000
#define mod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define eps 0.00000000001
#define startend(x) x.begin(), x.end()
#define maxn 25'000
typedef long long ll;
typedef long double ld;

long long n, k;
vector<int> S, diff, mn;
vector<int> res_arr;

bool check(vector<int> &p) {
  vector<bool> is_elem(n + 1);
  res_arr.resize(n + 1);
  debug(p);
  for (int i = 0; i < (int)is_elem.size(); i++) {
    debug(res_arr);
    debug(is_elem);
    int min_idx = mn[p[i]];
    int min_val = 0;
    while (is_elem[++min_val]);
    debug(min_val, min_idx);
    res_arr[min_idx] = min_val;
    is_elem[min_val] = true;

    for (int j = min_idx - k; j >= 1; j -= k) {
      int val = res_arr[j] = res_arr[j + k] - diff[j];
      debug(j, val);
      if (val < 1 || val > n)
        return false;
      if (is_elem[val])
        return false;
      is_elem[val] = true;
    }

    for (int j = min_idx + k; j <= n; j += k) {
      int val = res_arr[j] = res_arr[j - k] + diff[j - k];
      debug(j, val);
      if (val < 1 || val > n)
        return false;
      if (is_elem[val])
        return false;
      is_elem[val] = true;
    }
  }
  int sum_len_k = 0;
  for (int i = 1; i <= k; i++) {
    sum_len_k += res_arr[i];
  }
  if (sum_len_k == S[1])
    return true;
  return false;
}

void solve() {
  cin >> n >> k;
  S.resize(n - k + 2);
  diff.resize(n - k + 1);
  mn.resize(k + 1);

  for (int i = 1; i <= n - k + 1; i++) {
    cin >> S[i];
    diff[i - 1] = S[i] - S[i - 1];
  }

  for (int i = 1; i <= k; i++) {
    int tmp = 0;
    mn[i] = i;
    pair<int, int> val_idx = {0, i};

    for (int j = i; j <= n - k; j += k) {
      tmp += diff[j];
      val_idx = min(val_idx, {tmp, j + k});
    }
  }
  debug(mn);

  vector<int> permutation(k);
  for (int i = 0; i < k; i++) {
    permutation[i] = i + 1;
  }

  vector<vector<int>> permutations;
  do {
    if (check(permutation)) {
      permutations.push_back(res_arr);
    }
  } while (next_permutation(startend(permutation)));

  sort(startend(permutations));

  cout << permutations.size() << "\n";
  for (auto elem : permutations) {
    for (int i = 1; i <= n; i++) {
      cout << elem[i] << " ";
    }
    cout << "\n";
  }
}

signed main() {
  fastio();
  if (maxn + 0 == 0)
    cerr << "WARNING - maxn is undefined\n";
  if (maxn + 0 <= 100)
    cerr << "warning - maxn might be too low\n";
  int t = 1;
  // scanf("%d", &t);
  while (t--) solve();
}