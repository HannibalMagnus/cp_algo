#include <iostream>
typedef long long ll;

using namespace std;

ll dp[1000006];

int main() {
    int n;
    scanf("%d%lld", &n, &dp[1]);
    for (int i = 2; i <= n; i++) {
        scanf("%lld", &dp[i]);
        dp[i] += min(dp[i - 1], dp[i - 2]);
    }
    printf("%lld\n", min(dp[n], dp[n - 1]));
}