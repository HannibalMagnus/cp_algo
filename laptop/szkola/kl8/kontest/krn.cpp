#include <iostream>
#include <queue>
#include <vector>

using namespace std;

vector <pair<int,int>> g[1000006];
int dist[1000006];
bool vis[1000006];
int n;

void dij(int x) {
    for (int i = 1; i <= n; i++) {
        dist[i] = 1e9 + 9;
    }
    dist[x] = 0;
    priority_queue<pair<int, int>> q;
    q.push({ 0, x });
    while (!q.empty()) {
        int v = q.top().second;
        q.pop();
        if (!vis[v]) {
            vis[v] = true;
            for (auto i : g[v]) {
                if (dist[i.first] > dist[v] + i.second) {
                    dist[i.first] = dist[v] + i.second;
                    q.push({ -dist[i.first], i.first });
                }
            }
        }
    }
}

int main() {
    int m, a, b;
    cin>>n>>m>>a>>b;
    for (int i=0; i<m; i++) {
        int ta, tb;
        cin>>ta>>tb;
        g[ta].push_back({tb, 0});
        g[tb].push_back({ta, 1});
    }
    dij(a);
    if (dist[b]>2*n) {
        cout<<-1;
    } else {
        cout<<dist[b];
    }
}