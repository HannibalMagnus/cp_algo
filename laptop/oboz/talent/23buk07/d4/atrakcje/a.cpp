#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>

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
#define check(x) if (!(x)) { cerr << "Check failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
#define check(x)
#endif
#define pii pair<int,int>
#define inf 2'000'000'000
#define mod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define maxn 8'000
typedef long long ll;

ll dp[10][maxn + 3];

signed main() {
    int n;
    scanf("%d", &n);
    string s;
    cin >> s;
    for (int i = 0; i < n; i++)
     dp[1][i] = 1;
    for (int i = n; i > 0; i--) {
        for (int j = 0; j <= i + 1; j++) {
            dp[0][j] = dp[1][j];
            dp[1][j] = 0;
        }
        for (int j = 0; j < i; j++) {
            dp[1][j] %= mod7;
            if (s[n - i] == '>')
             for (int k = 0; k < j; k++) {
                dp[1][k] += dp[0][j];
                dp[1][k] %= mod7;
            }
            else
             for (int k = j; k < i; k++) {
                dp[1][k] += dp[0][j];
                dp[1][k] %= mod7;
            }
        }
    }
    printf("%lld\n", dp[1][0] % mod7);
}
