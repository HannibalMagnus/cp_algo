#include <iostream>
#include <queue>
#include <vector>
#include <cmath>
#define mod 1'000'000'007
#define maxn 100'000
#define fi first
#define se second
typedef long double ld;
typedef long long ll;
typedef std::pair<std::pair<ld, ll>, int> ld_pair;

using namespace std;

priority_queue <ld_pair, vector<ld_pair>, greater<ld_pair> > pq;
int dist[maxn + 10];
bool vis[maxn + 10];
vector <pair <int, int>> g[maxn + 10];

ld_pair operator+(ld_pair x, pair <int, int> y) {
    x.fi.fi += log(y.se);
    x.fi.se *= y.se;
    x.fi.se %= mod;
    x.se = y.fi;
    return x;
}

void dijkstra(int x) {
    pq.push({{0, 1}, x});
    while (!pq.empty()) {
        int v = pq.top().se;
        if (!vis[v]) {
            auto dst = pq.top();
            vis[v] = true;
            dist[v] = dst.fi.se;
            for (auto i: g[v])
             if(!vis[i.fi])
             pq.push(dst + i);
        }
        pq.pop();
    }
}

int main() {
    int n, m;
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i++)
     dist[i] = -1;
    for (int i = 1; i <= m; i++) {
        int a, b, c;
        scanf("%d%d%d", &a, &b, &c);
        g[a].push_back({b, c});
        g[b].push_back({a, c});
    }
    dijkstra(1);
    for (int i = 2; i <= n; i++)
     printf("%d ", dist[i]);
    printf("\n");
}