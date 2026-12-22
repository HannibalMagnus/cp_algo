#include <iostream>
#include <vector>

using namespace std;

vector <int> g[10003];
int color[10003][10003];
void clear() {
    for (int i = 0; i < 1003; i++) g[i].resize(0);
    for (int i = 0; i < 1003; i++)
     for (int j = 0; j < 1003; j++)
     color[i][j] = 0;
}

bool paint(int v, int dest, int father = -1) {
    if (v == dest) {
        for (int i: g[v]) color[v][i] = color[i][v] = 0;
        return true;
    }
    int path_son = -1;
    for (int i: g[v])
     if (father != i)
     if(paint(i, dest, v))
     path_son = i;
    if (path_son != -1) {
        for (int i: g[v]) color[v][i] = color[i][v] = 0;
        color[v][path_son] = color[path_son][v] = 1;
        return true;
    }
    return false;
}

int count(int v, int dest, int father = -1) {
    if (v == dest) return 0;
    int mx = -100000;
    for (int i: g[v])
     if(i != father)
     mx = max(mx, count(i, dest, v) + color[i][v]);
    return mx;
}

void solve() {
    int n, q;
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n - 1; i++) {
        int a, b;
        scanf("%d%d", &a, &b);
        g[a].push_back(b);
        g[b].push_back(a);
    }
    while (q--) {
        int type, a, b;
        scanf("%d%d%d", &type, &a, &b);
        if (type == 1) paint(a, b);
        else printf("%d\n", count(a, b));
    }
}

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        solve();
        clear();
    }
}