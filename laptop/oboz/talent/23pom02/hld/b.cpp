#include <iostream>
#include <vector>

using namespace std;

vector <int> g[814];
int value[814];

int dfs(int v, int dest, int x = 0, int f = -1) {
    if (v == dest) return value[v] += x;
    int scr = -1;
    for (int i: g[v])
     if (i != f)
     scr = max(scr, dfs(i, dest, x, v));
    if (scr != -1) {
        value[v] += x;
        scr += value[v];
    }
    return scr;
}

int main() {
    int n, q;
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n - 1; i++) {
        int a, b;
        scanf("%d%d", &a, &b);
        g[a].push_back(b);
        g[b].push_back(a);
    }
    while (q--) {
        int type;
        scanf("%d", &type);
        if (type == 0) {
            int a, b, c;
            scanf("%d%d%d", &a, &b, &c);
            dfs(a, b, c);
        } else {
            int a, b;
            scanf("%d%d", &a, &b);
            printf("%d\n", dfs(a, b));
        }
    }
}