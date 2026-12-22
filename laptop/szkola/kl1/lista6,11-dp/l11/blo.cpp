#include <iostream>
#include <vector>
#define maxn 200000

using namespace std;

vector <int> g[maxn + 10];
int dp[maxn + 10][2];

void dfs(int v, int f) {
    int mx = 0;
    for (auto i: g[v]) {
        if (i != f) {
            dfs(i, v);
            dp[v][0] += dp[i][0];
            mx = max(mx, dp[i][1] - dp[i][0]);
        }
    }
    dp[v][1] = dp[v][0] + 1;
    dp[v][0] += mx;
}

int main() {
    if (maxn < 100) {
        cerr << "WARNING: `maxn` too low.\n";
    }
    int n;
    scanf ("%d", &n);
    for (int i = 1; i <= n - 1; i++) {
        int a, b;
        scanf("%d%d", &a, &b);
        g[a].push_back(b);
        g[b].push_back(a);
    }
    dfs(1, -1);
    printf("%d\n", dp[1][0]);
}