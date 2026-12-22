#include <iostream>
#include <vector>
#include <queue>
typedef long long ll;

using namespace std;

ll groups[6];

vector <int> g[40004];
int dist[40004];
bool visited[40004];
int bfs(int start) {
    int vis = 0;
    visited[start] = 1; dist[start] = 0;
    queue <int> q;
    q.push(start);
    while (!q.empty()) {
        vis++;
        int v = q.front();
        q.pop();
        if (start == 1) groups[dist[v]]++;
        else groups[5 - dist[v]]++;
        if (dist[v] < 2)
        for (auto i: g[v]) {
            if (!visited[i]) {
                q.push(i);
                visited[i] = 1;
                dist[i] = dist[v] + 1;
            }
        }
    }
    return vis;
}

int main() {
    int n, m;
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= m; i++) {
        int a, b;
        scanf("%d%d", &a, &b);
        g[a].push_back(b);
        g[b].push_back(a);
    }
    n -= bfs(1) + bfs(2);
    if (groups[1]> groups[4]) groups[2] += n;
    else groups[3] += n;
    ll should_be = 0;
    for (int i = 1; i <= 5; i++) {
        should_be += groups[i] * groups[i - 1] + groups[i] * (groups[i] - 1) / 2;
    }
    printf("%d\n", should_be - m);
}