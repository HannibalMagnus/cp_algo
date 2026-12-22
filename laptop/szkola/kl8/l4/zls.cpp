#include <iostream>

using namespace std;

int tab[55][55];
int dp[55][55];
int rt[55][55];

int main()
{
    int n, m;
    cin>>n>>m;
    rt[1][1]=1;
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) {
            cin>>tab[i][j];
        }
    }
    for(int i=1; i<=n; i++) {
        for(int j=1; j<=m; j++) {
            int x=max(dp[i][j-1], max(dp[i-1][j], dp[i-1][j-1]));
            //cout<<"do pola "<<i<<" "<<j<<" da sie dojsc za pomoca "<<x<<" stokrotek, czyli lacznie "<<x+tab[i][j]<<" stokrotek,";
            if (dp[i-1][j]==x) {
                rt[i][j]+=rt[i-1][j];
                //cout<<" z gory,";
            }
            if (dp[i][j-1]==x) {
                rt[i][j]+=rt[i][j-1];
                //cout<<" z lewej,";
            }
            if (dp[i-1][j-1]==x) {
                rt[i][j]+=rt[i-1][j-1];
                //cout<<" ze skosu,";
            }
            //cout<<" czyli lacznie na "<<rt[i][j]<<" sposobow\n";
            dp[i][j]=x+tab[i][j];
        }
    }
    cout<<rt[n][m];
}