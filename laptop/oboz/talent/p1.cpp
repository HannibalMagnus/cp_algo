#include <iostream>
#include <vector>
using num=int;

using namespace std;

num dp[1000][1000];
num mr[1001][1001];
num md[1001][1001];
num ly[1000];
num lx=0;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    dp[0][0]=1;
    num n, m;
    cin>>n>>m;
    dp[0][0]=1;
    for (num i = 0; i < n; ++i)
    {
        lx=0;
        for (num j = 0; j < m; ++j)
        {
            lx-=mr[i][j];
            ly[j]-=md[i][j];
            dp[i][j]+=ly[j]+lx;
            num a;
            cin>>a;
            if(i+a<=n)
            {
                md[i+a][j]-=dp[i][j];
            }
            if (j+a<=m)
            {
                mr[i][j+a]-=dp[i][j];
            }
            lx+=dp[i][j];
            ly[j]+=dp[i][j];
        }
    }
    cout<<dp[n-1][m-1];
}