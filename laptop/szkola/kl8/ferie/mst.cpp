#include <iostream>

using namespace std;

int dp[100005][3];

int main() {
    int z;
    cin>>z;
    while (z--) {
        int n;
        cin>>n;
        cin>>dp[0][1];
        for (int i=1; i<n; i++) {
            int t;
            cin>>t;
            dp[i][0]=max(dp[i-1][0], max(dp[i-1][1], dp[i-1][2]));
            dp[i][1]=dp[i-1][0]+t;
            dp[i][2]=dp[i-1][1]+t;
        }
        cout<<max(dp[n-1][0], max(dp[n-1][1], dp[n-1][2]));
        for (int i=0; i<n; i++) {
            dp[i][0]=dp[i][1]=dp[i][2]=0;
        }
    }
}