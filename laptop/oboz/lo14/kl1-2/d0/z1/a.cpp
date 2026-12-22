#include <iostream>
#include <algorithm>
#define maxn 17
#define maxk 21
#define inf 3000000000000000000
typedef long long ll;
const int base = 1 << maxn;

using namespace std;

// dp[i][k][1] - max, usuwamy wierzch. i, us. k par
// dp[i][k][0] - max, zostawiamy wierzch. i, us. k par

// dp[i][k][0] - max(dp[synów][k][0])
ll dp[base + 10][maxk][2];
void clear_dp() {
    for (int i = 0; i < (base << 1) + 10; i++) for (int k = 0; k < maxk; k++) {
        dp[i][k][1] = dp[i][k][0] = -inf;
        if (k == 0) dp[i][k][0] = 0;
    }
}
void print_dp(int n, int k) {
    int c = 0;
    int x = 1;
    for (int i = 1; i <= n; i++) {
        cerr << dp[i][k][1] << " ";
        c++;
        if (c == x) {
            c = 0, x *= 2;
            cerr << "\n";
        }
    }
    c = 0;
    x = 1;
    for (int i = 1; i <= n; i++) {
        cerr << dp[i][k][0] << " ";
        c++;
        if (c == x) {
            c = 0, x *= 2;
            cerr << "\n";
        }
    }
}

int t[(base << 1) + 10];
int t_pair(int x) {
    return t[2 * x - 1] + t[2 * x];
}

ll max_sum_k(int x, int k, bool take = false) {
    int max_k = k - (int)take;
    ll mx = -inf;
    //i = k w s1
    for (int i = 0; i <= max_k; i++) {
        ll s1 = dp[2 * x][i][0];
        if (take) s1 = max(s1, dp[2 * x][i][1]);
        ll s2 = dp[2 * x + 1][max_k - i][0];
        if (take) s2 = max(s2, dp[2 * x + 1][max_k - i][1]);
        mx = max(mx, s1 + s2);
    }
    return mx;
}

void set_dp(int x, int k) {
    for (int k2 = k; k2 >= 0; k2--) {
        // if (k == 0)
        // dp[x][k2][0] = max_sum_k(x, k2);
        if (k > 0)
        dp[x][k2][1] = max_sum_k(x, k2, 1) + t_pair(x);
    }
}

int main() {
    clear_dp();
    int n, k;
    scanf("%d%d", &n, &k);
    k >>= 1;
    for (int i = 1; i < (1 << (n + 1)) - 1; i++) {
        scanf("%d", &t[i]);
    }
    for (int i = (1 << n) - 1; i > 0; i--) {
        if (i >= (1 << (n - 1))) {
            dp[i][1][1] = t_pair(i);
            dp[i][0][0] = 0;
        } else {
            set_dp(i, k);
        }
    }
    // cerr << max_sum_k(1, 3, 1) << " " << max(dp[2][0][0], dp[2][0][1]) << " " << max(dp[3][2][0], dp[3][2][1]) << " " << dp[2][0][0] << " " << dp[2][0][1] << " " << dp[3][1][1] << "\n";
    // for (int i = 0; i <= k; i++) {
    //     cerr << "k: " << i << " ---------\n";
    //     print_dp((1 << n) - 1, i);
    // }
    ll mx = max(dp[1][k][0], dp[1][k][1]);
    for (int i = 0; i < k; i++) mx = max({mx, dp[1][i][0], dp[1][i][1]});
    printf("%lld\n", mx);
}