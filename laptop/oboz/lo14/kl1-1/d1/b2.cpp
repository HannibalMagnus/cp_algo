#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void bitprint(int b) {
    string s;
    while (b > 0) {
        if (b % 2 == 1) s += '1';
        else s += '0';
        b /= 2;
    }
    for (int i = s.size() - 1; i >= 0; i--) cerr << s[i];
    cerr << "\n";
}

bool bonus[123][123];
int block[123], father[123];
int dp[123][2];
vector <pair<int, int>> v;
vector <int> sons[123], g[123];
bool vis[123];

void dfs(int x) {
    // cerr << "'";
    for (auto i: g[x]) {
        if (vis[i]) {
            if (father[x] != i && !bonus[x][i]) v.push_back({i, x});
            bonus[x][i] = bonus[i][x] = true;
        } else {
            vis[i] = true;
            sons[x].push_back(i);
            father[i] = x;
            dfs(i);
        }
    }
}

void dps(int x) {
    // cerr << '"';
    // if (sons[x].size() == 0) {
    //     dp[x][0] = 0;
    //     dp[x][1] = 1 ^ block[x];
    //     return;
    // }
    int sm0 = 0, sm1 = 1;
    for (auto i: sons[x]) {
        dps(i);
        sm0 += max(dp[i][0], dp[i][1]);
        sm1 += dp[i][0];
    }
    if (block[x] == 1) sm1 = 0;
    dp[x][0] = sm0;
    dp[x][1] = sm1;
}

int main() {
    int n, m;
    scanf("%d%d", &n, &m);
    for (int i = 0; i < m; i++) {
        int a, b;
        scanf("%d%d", &a, &b);
        g[a].push_back(b);
        g[b].push_back(a);
    }
    vis[1] = true;
    dfs(1);
    // for (int i = 1; i <= n; i++) cerr << i << " " << father[i] << "\n";
    // for (int i = 1; i <= n; i++) {
    //     cerr << "\n" << i << "--\n";
    //     for (auto j: sons[i]) cerr << j << " ";
    // }
    // cerr << "\n";
    // for (auto i: v) cerr << i.first << " " << i.second << "\n";
    int mx = 0;
    for (int i = 0; i < (1 << v.size()); i++) {
        for (auto j: v) block[j.first] = block[j.second] = 0;
        // bitprint(i), cerr << "\n";
        for (int j = 0; j < (int)v.size(); j++) {
            if (((1 << j) & i) > 0) block[v[j].first] = 1;
            else block[v[i].second] = 1;
        }
        dps(1);
        // cerr << "\n";
        mx = max({mx, dp[1][1], dp[1][0]});
    }
    printf("%d\n", mx);
}