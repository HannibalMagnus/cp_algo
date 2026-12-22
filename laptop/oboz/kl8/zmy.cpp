#include <iostream>

using namespace std;

int dp[100000][2];

int main() {
    int n, temp;
    cin>>n;
    cin>>dp[0][0]>>dp[0][1]>>temp;
    for (int i=1; i<n; i++) {
        int a, b, c;
        cin>>a>>b>>c;
        dp[i][0]=min(dp[i-1][0], dp[i-1][1]+c)+a;
        dp[i][1]=min(dp[i-1][1], dp[i-1][0]+c)+b;
    }
    cout<<min(dp[n-1][0],dp[n-1][1]);
}