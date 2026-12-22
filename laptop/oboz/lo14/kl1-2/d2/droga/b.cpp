#include <iostream>
#include <vector>
#include <queue>
#include <assert.h>

using namespace std;

vector <int> g[20];

int dist[20];
bool visited[20];
void bfs() {
    visited[1] = 1; dist[1] = 0;
    for (int i = 2; i < 20; i++) visited[i] = false;
    queue <int> q;
    q.push(1);
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        for (auto i: g[v]) {
            if (!visited[i]) {
                q.push(i);
                visited[i] = 1;
                dist[i] = dist[v] + 1;
            }
        }
    }
}

bool find(vector <int> *v, int to_find) {
    for (auto i: *v) {
        if (to_find == i) return true;
    }
    return false;
}

bool check_edges(int bitmask, int n) {
    int bit = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; i + j <= n; j++) {
            if ((1 << bit) & bitmask) {
                if (find(&g[i], i + j)) return false;
            }
            bit++;
        }
    }
    return true;
}

void add_edges(int bitmask, int n) {
    int bit = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; i + j <= n; j++) {
            if ((1 << bit) & bitmask) {
                g[i].push_back(i + j);
                g[i + j].push_back(i);
            }
            bit++;
        }
    }
}

void remove_edges(int bitmask, int n) {
    int bit = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; i + j <= n; j++) {
            if ((1 << bit) & bitmask) {
                g[i].pop_back();
                g[i + j].pop_back();
            }
            bit++;
        }
    }
}

bool check(int bitmask, int n) {
    if (!check_edges(bitmask, n)) return false;
    add_edges(bitmask, n);
    bfs();
    remove_edges(bitmask, n);
    if (dist[2] < 5) return false;
    return true;
}

int pop_count(int bitmask) {
    int cnt = 0;
    for (int i = 0; i < 30; i++) {
        if (bitmask & (1 << i)) cnt++;
    }
    return cnt;
}

int main() {
    int n, m;
    scanf("%d%d", &n, &m);
    assert(n <= 7);
    for (int i = 1; i <= m; i++) {
        int a, b;
        scanf("%d%d", &a, &b);
        g[a].push_back(b);
        g[b].push_back(a);
    }
    int mx = 0;
    for (int i = 0; i < (1 << (n * (n - 1) / 2)); i++) {
        if (check(i, n)) mx = max(mx, pop_count(i));
    }
    printf("%d\n", mx);
}