#include <iostream>
#include <vector>

using namespace std;

bool visited[102];
vector <pair <int, int>> g; 

void dfs(int bitmask, int v) {
    for (int i = 0; i < g.size(); i++) {
        if ((bitmask & (1 << i)) && g[i].second == v) {
            visited[g[i].first] = true;
            dfs(bitmask, g[i].first);
        } else if (!(bitmask & (1 << i)) && g[i].first == v) {
            visited[g[i].second] = true;
            dfs(bitmask, g[i].second);
        }
    }
}

int main() {
    int n, mx = 0, mn = 753509;
    scanf("%d", &n);
    n--;
    g.resize(n);
    for (int i = 0; i < n; i++) scanf("%d%d", &g[i].first, &g[i].second);
    for (int i = 0; i < (1 << n); i++) {
        int cnt = 0;
        for (int j = 1; j <= n + 1; j++) {
            visited[j] = true;
            dfs(i, j);
            int lcnt = -1;
            for (int k = 1; k <= n + 1; k++) if (visited[k]) {
                visited[k] = false;
                lcnt++;
            }
            cnt += lcnt;
        }
        mn = min(mn, cnt);
        mx = max(mx, cnt);
    }
    printf("%d %d\n", mn, mx);
}