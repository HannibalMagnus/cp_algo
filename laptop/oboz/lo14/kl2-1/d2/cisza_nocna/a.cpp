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
#define maxn 2'000
typedef long long ll;
typedef long double ld;

ll arr[maxn + 5];
ll dp[maxn + 5][maxn + 5];
ll dp2[maxn + 5][maxn + 5];
void set_dp(int i, int j) {
    if (i >= 2) dp2[i][j] = max({dp[i - 1][j - 1] + arr[i], dp2[i - 2][j - 1] + arr[i - 1] + arr[i], dp2[i][j]});
    else dp2[i][j] = max(dp2[i][j], dp[i - 1][j - 1] + arr[i]);
    dp[i][j] = max({dp[i - 1][j], dp2[i][j], dp[i][j]});
    debug(i, j, dp[i][j], dp2[i][j]);
}
void clear_dp(int n, int k) {
    for (int i = 0; i <= n; i++) {
        dp[i][0] = 0;
        dp2[i][0] = -llinf;
        for (int j = 1; j <= k; j++) {
            dp[i][j] = -llinf;
            dp2[i][j] = -llinf;
        }
    }
}

void solve() {
    int n, k;
    scanf("%d%d", &n, &k);
    for (int i = 1; i <= n; i++) scanf("%lld", &arr[i]);
    if (2 * k >= n) {
        ll sum = 0;
        for (int i = 1; i <= n; i++) sum += arr[i];
        printf("%lld\n", sum);
        exit(0);
    }

    ll scr = 0;
    //case 1: bierzemy 1. element
    cerr << "case 1 -----------------------------------\n";
    clear_dp(n, k);
    dp[1][1] = dp2[1][1] = arr[1];
    for (int i = 0; i <= n; i++) dp[i][0] = -llinf;
    for (int i = 1; i <= n; i++)
     for (int j = 1; j <= k; j++)
     set_dp(i, j);
    debug(dp[n - 1][k], dp2[n - 1][k], arr[n]);
    scr = max({scr, dp[n - 1][k], dp2[n - 1][k] + arr[n]});
    //case 2: bierzemy 2. element
    cerr << "case 2 -----------------------------------\n";
    clear_dp(n, k);
    dp[2][1] = dp2[2][1] = arr[2];
    for (int i = 0; i <= n; i++) dp[i][0] = -llinf;
    for (int i = 1; i <= n; i++)
     for (int j = 1; j <= k; j++)
     set_dp(i, j);
    scr = max({scr, dp[n][k], dp2[n][k] + arr[1]});
    //case 3: nie bierzemy 1 ani 2
    cerr << "case 3 -----------------------------------\n";
    clear_dp(n, k);
    for (int i = 3; i <= n; i++)
     for (int j = 1; j <= k; j++)
     set_dp(i, j);
    scr = max(scr, dp[n][k]);
    printf("%lld\n", scr);
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //scanf("%d", &t);
    while (t--) solve();
}
