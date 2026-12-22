#include <iostream>

using namespace std;
using num=int;

num dp[1000][1000];
num tab[1000][1000];
num r[1000];

int main() {
    num n, m;
    cin>>n>>m;
    for(num i=0; i<n; ++i) {
        for(num j=0; j<m; ++j) {
            cin>>tab[i][j];
        }
    }
    
    for(num i=0; i<m; i++) {
        for(num j=0; j<n; j++) {
            if(i==0) {
                dp[j][i]=tab[j][i];
            } else if(j==0) {
                dp[j][i]=tab[j][i]+min(dp[j][i-1],dp[j+1][i-1]);
            } else if(j==n-1) {
                dp[j][i]=tab[j][i]+min(dp[j][i-1],dp[j-1][i-1]);
            } else {
                dp[j][i]=tab[j][i]+min(dp[j][i-1],min(dp[j+1][i-1],dp[j-1][i-1]));
            }
        }
    }
    
    num mn=1000000007;
    num index=0;
    for(num i=0; i<n; i++) {
        if(dp[i][m-1]<mn) {
            mn=dp[i][m-1];
            index=i;
        }
    }
    r[m-1]=index;
    for(num i=m-1; i>0; i--) {
        if(index==0) {
            if(dp[index][i-1]>dp[index+1][i-1]) {
                index++;
            }
        } else if(index==n-1) {
            if(dp[index][i-1]>dp[index-1][i-1]) {
                index--;
            }
        } else {
            if(dp[index][i-1]>dp[index+1][i-1]&&dp[index-1][i-1]>dp[index+1][i-1]) {
                index++;
            }
            if(dp[index][i-1]>dp[index-1][i-1]&&dp[index+1][i-1]>dp[index-1][i-1]) {
                index--;
            }
        }
        r[i-1]=index;
    }

    for(num i=0; i<m; i++){
        cout<<r[i]<<" ";
    }

    return 0;
}