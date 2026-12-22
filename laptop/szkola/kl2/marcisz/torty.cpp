#include <iostream>
#include <set>
#include <algorithm>
#include <vector>
#include <queue>
#include <unordered_map>
#include <assert.h>
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/trie_policy.hpp>
//using namespace __gnu_pbds

using namespace std;

template<class A, class B>
ostream& operator<<(ostream& o, const pair<A, B>& p) {
    return o << '(' << p.first << ", " << p.second << ')';
}
ostream& operator<<(ostream& o, const tuple<int,int,int>& p) {
    return o << '(' << get<0>(p) << ", " << get<1>(p) << ", " << get<2>(p) << ')';
}
template<class T>
auto operator<<(ostream& o, const T& x) -> decltype(x.end(), o) {
    o << '{';
    int i = 0;
    for (const auto& e : x) {
        o << (", ") + 2 * !i++ << e;
    }
    return o << '}';
}
//#define DEBUG
#ifdef DEBUG
#define fastio()
#define debug(x...) cerr << "[" #x "]: ", [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << '\n'
#define asrt(x) if (!(x)) { cerr << "Check failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
#define asrt(x)
#endif
#define pii pair<int,int>
#define inf 2'000'000'000
#define llinf 8'000'000'000'000'000'000
#define mod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define eps 1e-13
#define all(x) x.begin(),x.end()
#define maxn 1'000'000
typedef long long ll;
typedef long double ld;

int arr1[maxn];
int arr2[maxn];
int pos1[maxn];
int pos2[maxn];
set <tuple <int, int, int> > st;
unordered_map <int, unordered_map<int, int> > dp;
unordered_map <int, unordered_map<int, bool> > dp_is;

int get_dp(int i, int j) {
    debug(i, j);
    if (i <= 0 || j <= 0) return 0;
    if (dp_is[i][j]) return dp[i][j];
    auto it = st.upper_bound({i - j, -i, -j});
    if (it == st.end()) return 0;
    auto [diff_ij, i2, j2] = *it;
    if (diff_ij != i - j) return 0;
    dp_is[i][j] = true;
    return dp[i][j] = min(get_dp(-i2 - 1, -j2), get_dp(-i2, -j2 - 1)) + 1;
}

void solve() {
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) scanf("%d", &arr1[i]);
    for (int i = 1; i <= n; i++) scanf("%d", &arr2[i]);
    for (int i = 1; i <= n; i++) {
        pos1[arr1[i]] = i;
        pos2[arr2[i]] = i;
    }
    for (int i = 1; i <= n; i++) st.insert({pos1[i] - pos2[i], -pos1[i], -pos2[i]});
    debug(st);
    printf("%d\n", n + get_dp(n + 1, n + 1));
    debug(dp);
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    while (t--) solve();
}
