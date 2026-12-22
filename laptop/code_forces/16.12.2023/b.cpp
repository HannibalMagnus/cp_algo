#include <iostream>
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
template<class A, class B, class C>
ostream& operator<<(ostream& o, const tuple<A, B, C>& t) {
    return o << '(' << get<0>(t) << ", " << get<1>(t) << ", " << get<2>(t) << ')';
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
#define eps 0.00000000001
#define all(x) x.begin(),x.end()
#define decrease(x) x,vector<x>,greater<x>
#define maxn 100'000
typedef long long ll;
typedef long double ld;

vector <int> g[maxn + 5];
int dp[maxn + 5][2];

// void set_dp(int v, int father = -1) {
//     int sum0 = 0;
//     int whatever = 0;
//     for (int i: g[v])
//      if (i != father) {
//         set_dp(i, v);
//         // d = min({d, {dp[i][1] - dp[i][0], d.first}, {d.first, dp[i][1] - dp[i][0]}});
//         if (dp[i][0] == dp[i][1]) whatever++;
//         sum0 += dp[i][0];
//     }
//     int children = g[v].size() - (father != -1);
//     debug(v, father, children, whatever, sum0);
//     if (children == 0) {
//         dp[v][0] = 0;
//         dp[v][1] = 1;
//         debug(dp[v][0], dp[v][1]);
//         return;
//     }
//     dp[v][0] = sum0 + max((children + 1) / 2 - whatever, 0);
//     dp[v][1] = dp[v][0] + min((children % 2 == 0), 2 * whatever > children - 1);
//     debug(dp[v][0], dp[v][1]);
// }

void solve() {
    int n;
    scanf("%d", &n);
    for (int i = 1; i < n; i++) {
        int a, b;
        scanf("%d%d", &a, &b);
        g[a].push_back(b);
        g[b].push_back(a);
    }
    // set_dp(1);
    int scr = 1;
    for (int i = 1; i <= n; i++) scr += (g[i].size() == 1);
    printf("%d\n", scr / 2);
    // printf("%d\n", min(dp[1][0], dp[1][1]));
    for (int i = 1; i <= n; i++) {
        g[i].clear();
        // dp[i][0] = dp[i][1] = 0;
    }
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    scanf("%d", &t);
    while (t--) solve();
}
