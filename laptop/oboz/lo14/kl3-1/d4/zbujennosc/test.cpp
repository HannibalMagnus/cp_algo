#include <iostream>

using namespace std;

int dp[200];

int main() {
    int n;
    cin >> n;
    dp[1] = dp[2] = 1;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j < i - 1; j++) {
            dp[i] = max(dp[i], dp[j] + dp[i - j + 1]);
        }
        dp[i] += 1;
        cout << i << " " << dp[i] << "\n";
    }
    return 0;
}