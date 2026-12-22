#include <iostream>

using namespace std;

int dp[100];

int main() {
    int n;
    cin >> n;
    dp[1] = 1;
    for (int i = 2; i <= n; i++) {
        for (int j = 2; j <= i - 2; j++) 
         dp[i] += dp[j] * dp[i - j];
        cout << dp[i] << " ";
    }
    cout << "\n";
}