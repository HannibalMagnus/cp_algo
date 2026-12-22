#include <iostream>
#include <vector>

using namespace std;

vector <int> g[50004], h[50004];
bool visited[50004];

int dfs(int v, int c, int d) {
    visited[v]=true;
    for (int i=0; i<g[v].size(); i++) {
        if (!visited[g[v][i]]) {
            if (g[v][i]==c) {
                return d+1;
            } else {
                return dfs(g[v][i], c, d+1);
            }
        }
    }
    for (int i=0; i<h[v].size(); i++) {
        if (!visited[h[v][i]]) {
            if (h[v][i]==c) {
                return d;
            } else {
                return dfs(h[v][i], c, d);
            }
        }
    }
    return -1;
}

int main() {
    int n;
    cin>>n;
    for (int i=1; i<n; i++) {
        int a, b;
        cin>>a>>b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    int m;
    cin>>m;
    for (int i=0; i<n+m-1; i++) {
        char c;
        cin>>c;
        if (c=='W') {
            int a;
            cin>>a;
            cout<<dfs(1, a, 0)<<"\n";
        } else {
            int a, b;
            cin>>a>>b;
            for (int i=0; i<g[a].size(); i++) {
                if (g[a][i]==b) {
                    g[a][i]=a;
                }
            }
            for (int i=0; i<g[b].size(); i++) {
                if (g[b][i]==a) {
                    g[b][i]=b;
                }
            }
            h[a].push_back(b);
            h[b].push_back(a);
        }
    }
}