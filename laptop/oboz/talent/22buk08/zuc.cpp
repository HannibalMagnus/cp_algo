#include <iostream>
#include <vector>
#include <queue>

using namespace std;

vector <int> g[1000006];
vector <int> snails;
bool visited[1000006];
int dist[1000006];
bool snail[1000006];

int bfs(int v) {
    int mx = 0;
    priority_queue <int> q;
    q.push(v);
    visited[v] = true;
    dist[v] = 0;
    while (!q.empty()) {
        v = q.top();
        q.pop();
        if (dist[v] % 2 == 1 && snail[v]) return -1;
        else if (snail[v]) mx = max(mx, dist[v]);
        for (int i: g[v]) {
            if (!visited[i]) {
                dist[i] = dist[v] + 1;
                q.push(i);
                visited[i] = true;
            }
        }
    }
    return mx;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    int k;
    cin >> k;
    for (int i = 0; i < k; i++) {
        int x;
        cin >> x;
        snails.push_back(x);
        snail[x] = true;
    }
    int mx = 0;
    for (auto i : snails) {
        int x = bfs(i);
        if (x < 0) {
            cout << "NIE";
            return 0;
        }
        mx = max(mx, x);
        for (int j = 0; j < n; j++) {
            dist[i] = 0;
            visited[i] = false;
        }
    }
    cout << mx / 2;
}