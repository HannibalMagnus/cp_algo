#include <iostream>
#include <vector>
#include <queue>

using namespace std;

vector <int> g[200005];
bool vis[200005];
int nxt[200005][20];

// void bfs(int x) {
//     queue<int> q;
//     q.push(x);
//     bvis[x] = true;
//     while (!q.empty()) {
//         int v = q.front();
//         q.pop();
//         for (auto i: g[v]) {
//             if (!bvis[i]) {
//                 q.push(i);
//                 bvis[i] = true;
//                 dist[i] = dist[v] + 1;
//             }
//         }
//     }
// }

void dfs(int v, int oj) {
    nxt[v][0] = oj;
    for(auto x : g[v]) {
        if(x != oj) {
            dfs(x, v);
        }
    }
}
//wywolujesz od (1, 1)
int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n;
    cin >> n;
    for (int i = 1; i < n; i++) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    dfs(1, 1);
    for (int j = 1; j < 20; j++) {
        for (int i = 1; i <= n; i++) {
            nxt[i][j] = nxt[nxt[i][j-1]][j-1];
        }
    }
    int q;
    cin >> q;
    for (int i = 1; i <=q; i++) {
        int a, d;
        cin >> a >> d;
        for (int j = 19; j >= 0; j--) {
            if (d >= (1 << j)) {
                a = nxt[a][j];
                d -= (1 << j);
            }
        }
        cout << a << "\n";
    }
}