#include <iostream>

using namespace std;

int perm[100'005];
bool vis[100'005];

int find_cycle(int v) {
    if (vis[v]) return 0;
    vis[v] = true;
    return 1 + find_cycle(perm[v]);
}

int main() {
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) scanf("%d", &perm[i]);
    int mx = 0;
    for (int i = 1; i <= n; i++)
     if (!vis[i]) {
        int l = find_cycle(i);
        // cerr << l << "\n";
        if (l <= 2) mx = max(mx, 1);
        else if (l & 1) mx = max(mx, 3);
        else mx = max(mx, 2);
    }
    printf("%d\n", mx);
}