#include <iostream>
#include <queue>
typedef std::pair<int, int> pii;

using namespace std;

vector <pii> g[20000];
int dist[20000];
bool vis[20000];
priority_queue <pii, vector <pii>, greater<pii>> pq;

void dijkstra(int x) {
    pq.push({0, x});
    while (!pq.empty()) {
        int v = pq.top().second;
        if (!vis[v]) {
            dist[v] = pq.top().first;
            vis[v] = true;
            for (auto i: g[v])
             if (!vis[i.first])
             pq.push({dist[v] + i.second, i.first});
        }
        pq.pop();
    }
}

int main() {
    int n, m;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        int x;
        scanf("%d", &x);
        g[i].push_back({i + n, x / 2});
    }
    scanf("%d", &m);
    for (int i = 1; i <= m; i++) {
        int a, b, c;
        scanf("%d%d%d", &a, &b, &c);
        g[a].push_back({b, c});
        g[a + n].push_back({b + n, c});
    }
    dijkstra(1);
    printf("%d\n", dist[n + 1]);
}