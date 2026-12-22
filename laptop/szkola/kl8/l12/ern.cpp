#include <iostream>
#include <vector>

using namespace std;

vector <int> g[100005];
bool visited[100005];

void dfs(int v) {
    visited[v]=true;
    for (auto i: g[v]) {
        if (!visited[i])
            dfs(i);
    }
    cout<<v<<" ";
}

int main() {
    int n, m;
    cin>>n>>m;
    for (int i=0; i<m; i++) {
        int a, b;
        cin>>a>>b;
        g[b].push_back(a);
    }
    for (int i=1; i<=n; i++) {
        if (!visited[i])
            dfs(i);
    }
}