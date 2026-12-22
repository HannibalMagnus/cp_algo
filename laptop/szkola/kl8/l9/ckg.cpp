#include <iostream>
#include <vector>
#include <queue>

using namespace std;

char tab[1003][1003];
vector <int> g[2000006];
queue <int> q;
bool visited[2000006];
int dist[2000006];

int main()
{
    int n, m, s;
    cin>>n>>m;
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) {
            cin>>tab[i][j];
            if (tab[i][j]=='S')
                s=i*1005+j;
        }
    }
    for (int i=0; i<n+1; i++) {
        tab[i][0]=tab[i][m+1]='#';
    }
    for (int i=0; i<=m+1; i++) {
        tab[0][i]=tab[n+1][i]='#';
    }
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) {
            //kropki i konce
            if (tab[i-1][j]=='.'||tab[i-1][j]=='K')
                g[i*1005+j].push_back((i-1)*1005+j);
            if (tab[i+1][j]=='.'||tab[i+1][j]=='K')
                g[i*1005+j].push_back((i+1)*1005+j);
            if (tab[i][j-1]=='.'||tab[i][j-1]=='K')
                g[i*1005+j].push_back((i)*1005+j-1);
            if (tab[i][j+1]=='.'||tab[i][j+1]=='K')
                g[i*1005+j].push_back((i)*1005+j+1);
            //v
            if (tab[i+1][j]=='v')
                g[i*1005+j].push_back((i+1)*1005+j+1005);
            if (tab[i][j-1]=='v')
                g[i*1005+j].push_back((i)*1005+j-1+1005);
            if (tab[i][j+1]=='v')
                g[i*1005+j].push_back((i)*1005+j+1+1005);
            //^
            if (tab[i-1][j]=='^')
                g[i*1005+j].push_back((i-1)*1005+j-1005);
            if (tab[i][j-1]=='^')
                g[i*1005+j].push_back((i)*1005+j-1+1005);
            if (tab[i][j+1]=='^')
                g[i*1005+j].push_back((i)*1005+j+1-1005);
            //>
            if (tab[i-1][j]=='>')
                g[i*1005+j].push_back((i-1)*1005+j+1);
            if (tab[i+1][j]=='>')
                g[i*1005+j].push_back((i+1)*1005+j+1);
            if (tab[i][j+1]=='>')
                g[i*1005+j].push_back((i)*1005+j+1+1);
            //<
            if (tab[i-1][j]=='<')
                g[i*1005+j].push_back((i-1)*1005+j-1);
            if (tab[i+1][j]=='<')
                g[i*1005+j].push_back((i+1)*1005+j-1);
            if (tab[i][j-1]=='<')
                g[i*1005+j].push_back((i)*1005+j-1-1);
        }
    }
    q.push(s);
    visited[s]=true;
    while (!q.empty()) {
        int v=q.front();
        q.pop();
        if (tab[v/1005][v%1005]=='K') {
            cout<<dist[v];
            return 0;
        }
        //cout<<"```rozpatruje wierzcholek "<<v/1005<<" "<<v%1005<<"\n";
        for (auto i: g[v]) {
            //cout<<"rozpatruje sasiada "<<i/1005<<" "<<i%1005<<"\n";
            if (!visited[i]) {
                //cout<<"dodaje "<<i/1005<<" "<<i%1005<<" do kolejki z dystansem ";
                q.push(i);
                visited[i]=true;
                dist[i]=dist[v]+1;
                //cout<<dist[i]<<"\n";
            }
        }
    }
    cout<<-1;
    return 0;
}