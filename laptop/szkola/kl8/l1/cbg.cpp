#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

vector <int> g[1000006];
queue <int> q;
bool visited[1000006];
int color[1000006];

int check() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int n, m;
    cin>>n>>m;
    for (int i=0; i<m; i++) {
        int a, b;
        cin>>a>>b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    for (int j=1; j<=n; j++) {
        if (!visited[j]) {
            //cout<<"puszczam bfs'a po "<<j<<"\n";
            q.push(j);
            visited[j]=true;
            color[j]=1;
            while (!q.empty()) {
                int v=q.front();
                q.pop();
                //cout<<"```rozpatruje wierzcholek "<<v<<"\n";
                for (auto i: g[v]) {
                    //cout<<"rozpatruje sasiada "<<i<<"\n";
                    if (color[i]==color[v]) {
                        //cout<<"kolizja na "<<i<<" "<<j<<"\n";
                        cout<<"NIE\n";
                        return n;
                    }
                    if (!visited[i]) {
                        //cout<<"dodaje "<<i<<" do kolejki z kolorem ";
                        q.push(i);
                        visited[i]=true;
                        color[i]-=color[v];
                        //cout<<color[i]<<"\n";
                    }
                }
            }
        }
    }
    cout<<"TAK\n";
    return n;
}

int main() {
    int t;
    cin>>t;
    while (t--) {
        int x=check();
        for (int i=1; i<=x+1; i++) {
            g[i].resize(0);
            visited[i]=false;
            color[i]=0;
        }
        while (!q.empty()) {
            q.pop();
        }
    }
}