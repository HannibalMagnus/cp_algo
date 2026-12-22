#include <bits/stdc++.h>
typedef long long ll;

using namespace std;

ll n, m, k;
ll graph[105][105];
void warshal(){
    for(ll l=1;l<=n;l++){
        for(ll i=1;i<=n;i++){
            for(ll j=1;j<=n;j++){
                graph[i][j]=min(graph[i][j],graph[i][l]+graph[l][j]);
            }
        }
    }

}
void update(ll a,ll b,ll c){
    for(ll i=1;i<=n;i++){
        for(ll j=1;j<=n;j++){
            graph[i][j]=min(graph[i][j],graph[i][a]+graph[b][j]+c);
            graph[i][j]=min(graph[i][j],graph[i][b]+graph[a][j]+c);
        }
    }
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    cin>>n>>k>>m;
    for(int i=1;i<=n;i++){
        fill(graph[i],graph[i]+105,INT_MAX);
    }
    for(int i=0;i<=n;i++){
        graph[i][i]=0;
    }

    for(int i=0;i<k;i++){
        ll a,b, c;
        cin >> a >> b >> c;
        graph[b][a] = graph[a][b] = min(graph[a][b], c);
    }
    warshal();
    for(int i=0;i<m;i++){
        ll a,b,c;
        cin>>a>>b;
        cin>>c;
        if(graph[1][n]>graph[1][a]+c+graph[b][n] || graph[1][n]>graph[1][b]+c+graph[a][n] ){
            graph[a][b]=c;
            graph[b][a]=c;
            update(a,b,c);
            cout<<"1\n";
        }else cout<<"0\n";

    }

    return 0;
}