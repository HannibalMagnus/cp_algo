#include <iostream>

using namespace std;

int dp[100005];

int main() {
    int t;
    cin>>t;
    while (t--) {
        int a, b;
        cin>>a>>b;
        for (int i=a; i<=b; i++) {
            dp[i]=0;
        }
        dp[a]=1;
        for (int i=a; i<b; i++) {
            if (dp[i]!=0) {
                for (int j=2; j*j<=i; j++) {
                    if (i%j==0) {
                        if (dp[i+j]==0||dp[i+j]>dp[i]+1) {
                            dp[i+j]=dp[i]+1;
                        }
                        if (dp[i+i/j]==0||dp[i+i/j]>dp[i]+1) {
                            dp[i+i/j]=dp[i]+1;
                        }
                    }
                }
            }
        }
        cout<<dp[b]-1<<"\n";
    }
}