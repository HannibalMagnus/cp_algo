#include <iostream>
#include <vector>

using namespace std;

string s;
int graph[2137][30];
void clear_graph(int n) {for (int i = 0; i <= n; i++) for (int j = 0; j < 30; j++) graph[i][j] = -1;}
pair <int, int> dfs(int v, int i, int k, int ssp = 0) {
    // cerr << v << " " << i << " " << k << " " << ssp << "\n";
    if (i > k) return {v, ssp};
    if (graph[v][s[i] - 'a'] == -1) {
        // cerr << "'";
        return dfs(0, i + 1, k, ssp + 1);
    } else {
        return dfs(graph[v][s[i] - 'a'], i + 1, k, ssp);
    }
}

int main() {
    int n, m, q;
    scanf("%d%d%d", &n, &m, &q);
    clear_graph(n);
    for (int i = 1; i <= n; i++) {
        int p;
        char c;
        cin >> p >> c;
        graph[p][c-'a'] = i;
    }
    cin >> s;
    while (q--) {
        int a, b;
        scanf("%d%d", &a, &b);
        auto x = dfs(0, a - 1, b - 1);
        printf("%d %d\n", x.second, x.first);
    }
}