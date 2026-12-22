#include <iostream>
#include <vector>
#include <queue>

using namespace std;

bool even[100005];
bool visited[100005];
queue <int> clr;
int edges[100005];
queue <int> q;
vector <int> graph[100005];

void bfs() {
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        // cout << "v to " << v << " i ma parzystosc " << even[v] + 1 << "\n";
        for (auto i: graph[v]) {
            if (!visited[i] || (!even[v] && !even[i])) {
                // cout << "dodaje " << i << "\n";
                visited[i] = true;
                clr.push(i);
                if (!even[v] && !even[i]) even[i] = true;
                q.push(i);
            }
        }
    }
}

int main() {
    int n;
    cin >> n;
    for (int i = 1; i < n; i++) {
        int a, b;
        cin >> a >> b;
        graph[a].push_back(b);
        graph[b].push_back(a);
        edges[a]++;
        edges[b]++;
    }
    int max_edges = 0;
    for (int i = 1; i <= n; i++) {
        max_edges = max(max_edges, edges[i]);
    }
    if (max_edges == 2 && n % 2 == 0) {
        cout << "Second";
        return 0;
    }
    for (int i = 1; i <= n; i++) {
        if (edges[i] == 1) {
            // cout << i << " jest lisciem\n";
            visited[i] = true;
            q.push(i);
        }
    }
    bfs();
    for (int i = 1; i <= n; i++) {
        int vr = 0;
        for (auto v: graph[i]) {
            if (!even[v]) vr++;
        }
        if (vr >= 2) {
            cout << "First";
            return 0;
        }
    }
    cout << "Second";
}