#include <iostream>
#include <vector>
#include <queue>

using namespace std;

vector <int> g[100005];
queue <int> q;
bool visited[100005];
int dist[100005];

int main() {
    int n, m, s, d;
    cin>>n>>m>>s>>d;
    for (int i=0; i<m; i++) {
        int a, b;
        cin>>a>>b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    q.push(s);
    visited[s]=true;
    while (!q.empty()) {
        int v=q.front();
        q.pop();
        for (auto i: g[v]) {
            if (!visited[i]) {
                dist[i]=dist[v]+1;
                q.push(i);
                visited[i]=true;
            }
        }
    }
    for (int i=0; i<d; i++) {
        int a, b;
        cin>>a>>b;
        cout<<dist[a]+dist[b]<<"\n";
    }
    return 0;
}