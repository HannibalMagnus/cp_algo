#include <iostream>
#include <vector>

using namespace std; 

vector <int> g[69];
vector <pair <int, int> > edges;
bool bad_edges[69][69];
void set_bad_edges(int bitmask, bool value) {
    for (int i = 0; i < edges.size(); i++) {
        if ((1 << i) & bitmask) {
            bad_edges[edges[i].first][edges[i].second] = bad_edges[edges[i].second][edges[i].first] = value;
        }
    }
}

int color[69];
void clear_color() {
    for (int i = 0; i < 69; i++) color[i] = 0;
}
bool dfs(int v) {
    for (auto i: g[v])
     if (!bad_edges[v][i]) {
        if (color[i] == color[v]) return false;
        if (color[i] == 0) {
            color[i] = -color[v];
            if (!dfs(i)) return false;
        }
    }
    return true;
}
bool check_coloring() {
    clear_color();
    color[1] = 1;
    return dfs(1);
}

bool visited[69];
void clear_vis() {
    for (int i = 0; i < 69; i++) visited[i] = false;
}

int dfs2(int v) {
    visited[v] = true;
    int adj = 1;
    for (auto i: g[v])
     if (!bad_edges[v][i])
     if (!visited[i])
     adj += dfs2(i);
    return adj;
}

bool check_coherency(int n) {
    clear_vis();
    return dfs2(1) == n;
}

int main() {
    int n, m;
    scanf("%d%d", &n, &m);
    for (int i = 0; i < m; i++) {
        int a, b;
        scanf("%d%d", &a, &b);
        g[a].push_back(b);
        g[b].push_back(a);
        edges.push_back({a, b});
    }
    if (!check_coherency(n)) {
        printf("0\n");
        return 0;
    }
    int b = 0;
    for (int i = 0; i < (1 << m); i++) {
        set_bad_edges(i, true);
        // cerr << i << " " << check_coloring() << " " << check_coherency(n) << "\n";
        b += (int)(check_coloring() && check_coherency(n));
        set_bad_edges(i, false);
    }
    printf("%d\n", b);
}