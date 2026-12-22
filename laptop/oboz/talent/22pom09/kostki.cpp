#include <iostream>
typedef long long ll;

using namespace std;

int mod = 998244353;
unsigned int dp[20004][20004];

int mult(int a, int b) {
    ll la = a, lb = b;
    int x = (la * lb) % mod;
    return x;
}

int exp(int a, int b) {
    if (b == 0) {
        return 1;
    }
    int c=exp(a, b / 2);
    if (b % 2 == 0) {
        return mult(c, c);
    }
    return mult(mult(c, c), a);
}

int dv(int a, int b) {
    return mult(a, exp(b, mod - 2));
}

int main() {
    int n, k;
    scanf("%d%d", &n, &k);
    dp[1][1] = dp[1][2] = dp[1][3] = dp[1][4] = dp[1][5] = dp[1][6] = 1;
    int scr = 0;
    if (n <= 6) scr = dv(1, 6);
    for (int i = 2; i <= k; i++) {
        for (int j = i; j <= 6 * i; j++) {
            dp[i][j] = dp[i][j-1] + dp[i-1][j-1];
            if (j >= 6) dp[i][j] -= dp[i-1][j-6];
            dp[i][j] %= mod;
        }
        scr += dv(dp[i][n], exp(6, i));
        scr %= mod;
    }
    printf("%d\n", dv(scr, k));
}