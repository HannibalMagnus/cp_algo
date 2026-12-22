#include <iostream>

using namespace std;

char b[1][3];
int dp[3][3];
int score=0;

int main() {
    int n;
    cin>>n;
    if (n==1) {
        char a, b, c;
        cin>>a>>b>>c;
        if (a=='.') {
            score++;
        }
        if (b=='.') {
            score++;
        }
        if (c=='.') {
            score++;
        }
    } else if (n==2) {
        char a, b, c, d, e, f;
        cin>>a>>b>>c>>d>>e>>f;
        if (a=='.' && f=='.') {
            score++;
        }
        if (c=='.' && d=='.') {
            score++;
        }
    } else {
        dp[0][0]=dp[0][1]=dp[0][2]=1;
        for (int i=0; i<n; i++) {
            cin>>b[0][0]>>b[0][1]>>b[0][2];
            dp[0][0]%=65535;
            dp[0][1]%=65535;
            dp[0][2]%=65535;
            if (b[0][0]!='x') {
                dp[2][1]+=dp[i][0];
                dp[1][2]+=dp[i][0];
            }
            if (b[0][1]!='x') {
                dp[2][0]+=dp[i][1];
                dp[2][2]+=dp[i][1];
            }
            if (b[0][2]!='x') {
                dp[2][1]+=dp[i][2];
                dp[1][0]+=dp[i][2];
            }
            dp[0][0]=dp[1][0];
            dp[0][1]=dp[1][1];
            dp[0][2]=dp[1][2];
            dp[1][0]=dp[2][0];
            dp[1][1]=dp[2][1];
            dp[1][2]=dp[2][2];
        }
        if (b[n-1][0]=='.') {
            score+=dp[n-1][0];
        }
        if (b[n-1][1]=='.') {
            score+=dp[n-1][1];
        }
        if (b[n-1][2]=='.') {
            score+=dp[n-1][2];
        }
    }
    cout<<score;
}