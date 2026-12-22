#include <iostream>

using namespace std;

int dp[10000007][4];

int main() {
    int n;
    cin>>n;
    dp[1][1]=1;
    dp[1][2]=1;
    dp[1][3]=1;
    for (int i=2; i<=n; i++) {
        dp[i][0]=(dp[i-1][1]+dp[i-1][2]+dp[i-1][3])%1000000007;
        dp[i][1]=(dp[i-1][2]+dp[i-1][3]+dp[i-1][0])%1000000007;
        dp[i][2]=(dp[i-1][3]+dp[i-1][1]+dp[i-1][0])%1000000007;
        dp[i][3]=(dp[i-1][2]+dp[i-1][1]+dp[i-1][0])%1000000007;
    }
    cout<<dp[n][0];
    return 0;
}