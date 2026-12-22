#include <iostream>

using namespace std;
using num=int;

num tab[1005][1005];
num dp[1005][1005];

void sto() {
    num n, m;
    cin>>n>>m;
    for (num i=1; i<=n; i++) {
        for (num j=1; j<=m; j++) {
            cin>>tab[i][j];
        }
    }
    for(num i=1; i<=n; i++) {
        for(num j=1; j<=m; j++) {
            dp[i][j]=tab[i][j]+max(dp[i][j-1],dp[i-1][j]);
        }
    }
    cout<<dp[n][m]<<"\n";
}

int main() {
    for(num i=0; i<1005; i++){
        tab[i][0]=0;
        tab[0][i]=0;
        dp[i][0]=0;
        dp[0][i]=0;
    }
    num t;
    cin>>t;
    for(num i=0; i<t; i++){
        sto();
    }
}