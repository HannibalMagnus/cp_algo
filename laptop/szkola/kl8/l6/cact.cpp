#include <iostream>

using namespace std;

int cact[500025];
long long dp[500025];

int main() {
    int n, k;
    cin>>n>>k;
    for (int i=0; i<n; i++) {
        cin>>cact[i];
    }
    for (int i=0; i<n+k; i++) {
        dp[i]=1e18;
    }
    dp[0]=cact[0];
    for (int i=0; i<n; i++) {
        // cout<<"```"<<i<<" "<<dp[i]<<"\n";
        for (int j=i+1; j<=i+k; j++) {
            dp[j]=min(dp[j], cact[j]+dp[i]);
            // cout<<j<<" "<<cact[j]<<" "<<dp[j]<<"\n";
        }
    }
    long long mn=1e18;
    for (int i=n-1; i<n+k-1; i++) {
        mn=min(mn, dp[i]);
    }
    cout<<mn;
    return 0;
}