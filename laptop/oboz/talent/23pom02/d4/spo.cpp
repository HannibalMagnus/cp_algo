#include <iostream>
#include <vector>
#define maxn 50'000
#define mod 201'314
#define pustka void
#define wektor vector

using namespace std;

wektor <int> g[maxn + 5];

int depth[maxn + 5];
int jump_pointer[maxn + 5][17];
bool visited[maxn + 5];
pustka process_graph(int v = 0, int father = 0) {
    visited[v] = true;
    depth[v] = depth[father] + 1;
    jump_pointer[v][0] = father;
    for (int i = 1; i < 17; i++) jump_pointer[v][i] = jump_pointer[jump_pointer[v][i - 1]][i - 1];
    for (int i: g[v]) 
     if (i != father)
     if (!visited[i])
     process_graph(i, v);
}

int lca(int a, int b) {
    if (depth[a] < depth[b]) swap(a, b);
    for (int i = 16; i >= 0; i--)
     if (depth[jump_pointer[a][i]] >= depth[b])
     a = jump_pointer[a][i];
    if (a == b) return a;
    for (int i = 16; i >= 0; i--)
     if (jump_pointer[a][i] != jump_pointer[b][i]) {
        a = jump_pointer[a][i];
        b = jump_pointer[b][i];
    }
    return jump_pointer[a][0];
}

int query(int x, int y1, int y2) {
    int scr = 0;
    for (int y = y1; y <= y2; y++) {
        // cerr << depth[lca(x, y)] << "'";
        scr += depth[lca(x, y)];
        scr %= mod;
    }
    return scr;
}

int main() {
    int n, q;
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n - 1; i++) {
        int t;
        scanf("%d", &t);
        g[t].push_back(i);
        g[i].push_back(t);
    }
    process_graph();
    // for (int i = 0; i < n; i++) {
    //     for (int j = 0; j < n; j++) cerr << jump_pointer[i][j] << " ";
    //     cerr << "\n";
    // }
    while (q--) {
        int a, b, c;
        scanf("%d%d%d", &b, &c, &a);
        // cerr << a << " " << b << " " << c << "\n";
        printf("%d\n", query(a, b, c));
        // cerr << '"';
    }
}