#include <iostream>
#define mod 1000000009
typedef long long ll;

using namespace std;

int dp[3003][3003];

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
    for (int i = 0; i < 3003; i++) {
        dp[i][0] = 1;
        dp[i][i] = 1;
    }
    for (int i = 2; i < 3003; i++) for (int j = i; j < 3003; j++) {
        dp[i][j] = dp[i - 1][j] + dp[i - 2][j - 1];
    }
    int q;
    scanf("%d", &q);
    while (q--) {
        int n, m;
        scanf("%d%d", &n, &m);
        int scr = exp(m, n - 1);
        for (int i = 1; i <= n / 2 - 1; i++) {
            scr += exp(m, n - 2 * dp[n-1][i] - 1);
            scr %= mod;
        }
        printf("%d\n", scr);
    }
}