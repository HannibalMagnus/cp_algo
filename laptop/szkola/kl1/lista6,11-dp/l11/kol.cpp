#include <iostream>
#include <vector>
#include <algorithm>
#define inf 1000000000

using namespace std;

vector <int> g[500005];

const int colors = 35;
int dp[500005][colors + 2];
pair <int, int> mn_dp[500005];
int get_mn(int x, int ex) {
    return (mn_dp[x].first == ex) ? mn_dp[x].second : mn_dp[x].first;
}

void dfs(int v, int f) {
    for (int i  = 1; i <= colors; i++) dp[v][i] = i;
    for (auto i: g[v]) {
        if (i != f) {
            dfs(i, v);
            for (int c = 1; c <= colors; c++) {
                dp[v][c] += get_mn(i, dp[i][c]);
            }
        }
    }
    mn_dp[v] = {inf, inf};
    for (int i = 1; i <= colors; i++) mn_dp[v] = min({mn_dp[v], {dp[v][i], mn_dp[v].first}, {mn_dp[v].first, dp[v][i]}});
}

int main() {
    cerr << (sizeof(dp) + sizeof(mn_dp) + sizeof(g)) / (1 << 20) << "\n";
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n - 1; i++) {
        int a, b;
        scanf("%d%d", &a, &b);
        g[a].push_back(b);
        g[b].push_back(a);
    }
    dfs(1, -1);
    printf("%d\n", mn_dp[1].first);
}