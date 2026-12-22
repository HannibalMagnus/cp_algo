#include <iostream>
#include <unordered_map>
const int maxn = 1000000, maxq = 100000;

using namespace std;

// int dp[maxn + 5,2 * maxn + 5];
// int dp[int i, int j) { return (i < 0 || j < 0 || i >= maxn + 5 || j >= 2 * maxn + 5) ? 0 : dp[i,j]; }

pair <int, int> queries[maxq + 5];

unordered_map<int, int> dp[maxn + 5];

int get_dp(int n, int k) {
    if ((n == 0 && k != 0) || n < 0 || k < 0) return 1;
    if (k == 0) return 2;
    if (dp[n][k]) return dp[n][k];
    return dp[n][k] = (get_dp(n - 1, k) + get_dp(n - 1, k - 1) + get_dp(n - 1, k - 2)) % 3 + 1;    
}

int main() {
    int q;
    scanf("%d", &q);
    int mxn = 0, mxk = 0;
    for (int i = 1; i <= q; i++) {
        // cerr << "'";
        int n, k;
        scanf("%d%d", &n, &k);
        queries[i] = {n, k};
        mxn = max(mxn, n);
        mxk = max(mxk, k);
        // cerr << '"';
    }
    // for (int i = 0; i <= mxn; i++) dp[{i, 0}] = 2;
    // for (int i = 0; i <= mxn; i++)
    //  for (int j = 1; j <= mxk; j++) {
    //     dp[{i, j}] = (dp[{i - 1, j}] + dp[{i - 1, j - 1}] + dp[{i - 1, j - 2}]) % 3 + 1;
    // }
    for (int i = 1; i <= q; i++) printf("%d\n", get_dp(queries[i].first, queries[i].second) - 1);
}