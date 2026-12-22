#include <iostream>
#include <unordered_map>
#include <string>
typedef long long ll;
const int maxn = 1000000, maxq = 100000;

using namespace std;

unordered_map<string, int> dp;

string pair_to_str(pair<ll, ll> x) {
    return to_string(x.first) + " " + to_string(x.second);
}

// int get_dp(ll n, ll k) {
//     if ((n == 0 && k >= 0) || n < 0 || k < 0) return 1;
//     if (k == 0) return 2;
//     string nk = pair_to_str({n, k});
//     if (dp[nk] > 0) return dp[nk];
//     if (n % 3 == 0 && k % 3 == 0) return get_dp(n / 3, k / 3);
//     return dp[nk] = (get_dp(n - 1, k) + get_dp(n - 1, k - 1) + get_dp(n - 1, k - 2)) % 3 + 1;    
// }

int get_dp(ll n, ll k) {
    if ((n == 0 && k >= 0) || n < 0 || k < 0) return 1;
    if (k == 0) return 2;
    // if (n % 3 == 0 && k % 3 == 0) return get_dp(n / 3, k / 3);
    // if (n % 3 == 0) return 0;
    return (get_dp(n - 1, k) + get_dp(n - 1, k - 1) + get_dp(n - 1, k - 2)) % 3 + 1;
}

int main() {
    ios_base::sync_with_stdio(false);
    int q;
    scanf("%d", &q);
    // int mxn = 0, mxk = 0;
    for (int i = 1; i <= q; i++) {
        // cerr << "'";
        int n, k;
        scanf("%d%d", &n, &k);
        printf("%d\n", get_dp(n, k) - 1);
        // cerr << '"';
    }
    // for (int i = 0; i <= mxn; i++) dp[{i, 0}] = 2;
    // for (int i = 0; i <= mxn; i++)
    //  for (int j = 1; j <= mxk; j++) {
    //     dp[{i, j}] = (dp[{i - 1, j}] + dp[{i - 1, j - 1}] + dp[{i - 1, j - 2}]) % 3 + 1;
    // }
    // for (int i = 1; i <= q; i++) printf("%d\n", get_dp(queries[i].first, queries[i].second) - 1);
}