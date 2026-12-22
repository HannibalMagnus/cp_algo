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
#define maxn 500
typedef long long ll;
typedef long double ld;

ll dp[maxn + 5][maxn + 5][2];
bool arr[maxn + 5];

void solve() {
    int n;
    cin >> n;
    arr[1] = true;
    for (int i = 2; i <= n; i++) {
        char c;
        cin >> c;
        arr[i] = (c == '+');
    }
    for (int j = 0; j <= n; j++)
     for (int i = 1; i + j <= n; i++) {
        if (j == 0) {
            if (i == 1) {
                dp[i][j][0] = 1;
                dp[i][j][1] = 0;
            } else {
                dp[i][j][0] = !arr[i];
                dp[i][j][1] = arr[i];
            }
        } else {
            for (int k = i; k < i + j; k++) {
                if (arr[k]) {
                    dp[i][i + j][0] = dp[i][k][1] * dp[k + 1][i + j][0];
                    dp[i][i + j][1] = dp[i][k][0] * dp[k + 1][i + j][1];
                } else {
                    dp[i][i + j][0] = dp[i][k][0] * dp[k + 1][i + j][0];
                    dp[i][i + j][1] = dp[i][k][1] * dp[k + 1][i + j][1];
                }
                dp[i][i + j][0] %= mod7;
                dp[i][i + j][1] %= mod7;
            }
        }
    }
    cout << dp[1][n][0] << "\n";
    
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //scanf("%d", &t);
    while (t--) solve();
}
