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
#define all(x) x.begin(),x.end()
#define maxn 8'000
typedef long long ll;

ll cost[maxn + 3];
ll profit[maxn + 3];

//ile najwięjcej pieniędzy można mieć robiąc j projektów do pozycji (i)
ll dp[3][maxn + 3];
void clear_dp(int start) {
    for (int i = 0; i < maxn + 3; i++)
     dp[0][i] = dp[1][i] = dp[2][i] = -inf;
    dp[0][0] = start;
}

void set_dp(int i, int j) {
    if (j != 0)
        if (dp[0][j - 1] >= cost[i])
         dp[1][j] = max(dp[0][j], dp[0][j - 1] + profit[i] - cost[i]);
        else
         dp[1][j] = dp[0][j];
    else
     dp[1][0] = dp[0][0];
    if (dp[1][j] < 0) dp[1][j] = -inf;
    debug(i, j, dp[1][j]);
}

void transpose_dp(int n) {
    for (int i = 0; i <= n; i++) {
        dp[0][i] = dp[1][i];
        dp[1][i] = -inf;
    }
}

signed main() {
    ll n, x;
    scanf("%d%d", &n, &x);
    clear_dp(x);
    for (int i = 1; i <= n; i++)
     scanf("%d", &cost[i]);
    for (int i = 1; i <= n; i++)
     scanf("%d", &profit[i]);
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j <= i; j++)
         set_dp(i, j);
        transpose_dp(i);
    }
    while (n--) {
        if (dp[0][n + 1] >= 0) {
            printf("%d\n", n + 1);
            return 0;
        }
    }
    printf("0\n");
}
