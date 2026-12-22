#include <bits/stdc++.h>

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
// #define DEBUG
#ifdef DEBUG
#define fastio()
#define debug(x...) cerr << "[" #x "]: ", [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << '\n'
#define check(x) if (!(x)) { cerr << "Check failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
#define check(x)
#endif
#define inf 2'000'000'000
typedef long long ll;

int arr[1'000 + 3];
int dp[3][10'000 + 4][2];
int get_dp(int x, int y, int z) {
    return (x < 0 || y < 0 || z < 0)? inf : dp[x][y][z];
}
void transpose_dp() {
    for (int i = 0; i <= 10'000; i++) {
        dp[0][i][0] = dp[1][i][0];
        dp[0][i][1] = dp[1][i][1];
    }
}
void clear_dp() {
    for (int i = 0; i < (int)(sizeof(dp) / sizeof(dp[0])); i++)
     for (int j = 0; j < (int)(sizeof(dp[i]) / sizeof(dp[i][0])); j++)
     dp[i][j][0] = dp[i][j][1] = inf;
}

void set_dp(int x, int y, int z) {
    if (y == 0) {
        if (z == 0) dp[1][y][z] = 0;
    } else if (z == 0) dp[1][y][z] = min(get_dp(0, y, 0), get_dp(0, y, 1));
    else dp[1][y][z] = min(get_dp(0, y - arr[x], 1), get_dp(0, y - arr[x], 0) + 1);
}

signed main() {
    clear_dp();
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        scanf("%d", &arr[i]);
    }
    dp[0][0][0] = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j <= 10'000; j++)
         set_dp(i, j, 0), set_dp(i, j, 1);
        transpose_dp();
    }
    // for (int i = 0; i <= n; i++)
    //  for (int j = 0; j <= 31; j++)
    //  for (int k = 0; k < 2; k++)
    //  if (dp[i][j][k] != inf)
    //  debug(i, j, k, dp[i][j][k]);
    int t;
    scanf("%d", &t);
    while (t--) {
        int x;
        scanf("%d", &x);
        x = min(dp[0][x][0], dp[0][x][1]);
        if (x == inf) printf("-1\n");
        else printf("%d\n", x);
    }
}