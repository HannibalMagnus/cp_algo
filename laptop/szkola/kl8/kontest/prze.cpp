#include <iostream>

using namespace std;

long long dp[1000006][3];
int tab[1000006];
bool b[1000006];

int main() {
    int n, k;
    cin>>n>>k;
    tab[0]=1000000009;
    for (int i=1; i<=n; i++) {
        cin>>tab[i];
    }
    for (int i=0; i<k; i++) {
        int t;
        cin>>t;
        b[t]=true;
    }
    for (int i=1; i<=n; i++) {
        dp[i][0]=dp[i-1][0];
        dp[i][1]=min(dp[i-1][0],dp[i-1][1]);
        dp[i][2]=min(dp[i-1][0],min(dp[i-1][1],dp[i-1][2]));
        if (b[i]) {
            dp[i][0]+=tab[i-1];
            dp[i][1]+=tab[i];
            dp[i][2]+=tab[i+1];
        }
    }
    cout<<min(dp[n][0],dp[n][1]);
}