#include <iostream>
#include <vector>

using namespace std;

int c=0;
vector <int> g[1000006];
bool visited[1000006];

void dfs(int v) {
    visited[v]=true;
    c++;
    for (auto i: g[v]) {
        if (!visited[i]) {
            dfs(i);
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int n, m;
    cin>>n>>m;
    for (int i=0; i<m; i++) {
        int a, b;
        cin>>a>>b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    dfs(0);
    cout<<c;
}