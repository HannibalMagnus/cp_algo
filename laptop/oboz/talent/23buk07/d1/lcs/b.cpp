#include <iostream>
#include <vector>
#define maxn 50'000

using namespace std;

vector <int> g[maxn + 10];
bool vis[maxn + 10];
void clear_vis(int n) {
    for (int i = 1; i <= n; i++) vis[i] = false;
}

int dfs(int v) {
    vis[v] = true;
    int scr = 1;
    for (int i: g[v])
     if (!vis[i])
     scr += dfs(i);
    return scr;
}

int dp[maxn + 10];

int get_dp(int v) {
    if (dp[v] != 0) return dp[v];
    dp[v] = 1;
    for (int i: g[v]) 
     dp[v] += get_dp(i);
    return dp[v];
}

int main() {
    int n, m;
    scanf("%d%d", &n, &m);
    while (m--) {
        int a, b;
        scanf("%d%d", &a, &b);
        g[a].push_back(b);
    }
    if (n <= 5'000 && m <= 5'000) {
        for (int i = 1; i <= n; i++) {
            printf("%d\n", dfs(i) - 1);
            clear_vis(n);
        }
    } else {
        for (int i = 1; i <= n; i++) {
            printf("%d\n", get_dp(i) - 1);
        }
    }
    return 0;
}