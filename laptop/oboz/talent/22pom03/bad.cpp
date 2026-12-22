#include <iostream>
#include <vector>
#include <queue>

using namespace std;

bool visited[1003];
int cancel[1003][1003];
vector <int> graph[1003];
queue <int> cycle;
bool impossible=false;

void dfs(int v, int x, int f) {
    visited[v] = true;
    cycle.push(v);
    int i = 0;
    while (i < graph[v].size()) {
        if (!visited[ graph[v][i] ] && graph[v][i] != x) {
            dfs(graph[v][i], v, f);
            return;
        }
        if (f == graph[v][i]) return;
        i++;
    }
    cout << "NIE";
    impossible=true;
}

int main() {
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int x;
            cin >> x;
            if (x == 1) graph[i].push_back(j);
            if (x == 2) cancel[i][j]++;
        }
    }
    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            dfs(i, -1, i);
            if (impossible) return 0;
            int a = cycle.front(), b, f;
            f = a;
            cycle.pop();
            while (!cycle.empty()) {
                b = cycle.front();
                cancel[a][b]++;
            }
        }
    }
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) cout << cancel[i][j] << " ";
        cout << "\n";
    }
}