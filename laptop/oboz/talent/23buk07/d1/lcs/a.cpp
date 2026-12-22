#include <iostream>
#include <algorithm>
#include <vector>
#define maxn 50'000

using namespace std;

vector <int> g[maxn + 5], gt[maxn + 5];
vector <int> order;
bool vis[maxn + 5];
void clear_vis() {
    for (int i = 0; i < sizeof(vis) / sizeof(vis[0]); i++) {
        vis[i] = false;
    }
}

void post_dfs(int v) {
    vis[v] = true;
    for (int i: g[v])
     if (!vis[i])
     post_dfs(i);
    order.push_back(v);
}

int scc[maxn + 5];
int scc_size[maxn + 5];
vector <int> gscc[maxn + 5];
bool scc_vis[maxn + 5];

void scc_dfs(int v, int scc_id) {
    scc[v] = scc_id;
    vis[v] = true;
    scc_size[scc_id]++;
    for (int i: gt[v]) {
        if (!vis[i])
         scc_dfs(i, scc_id);
        else if (scc[i] != scc[v])
         gscc[scc[i]].push_back(scc[v]);
    }
}

int get_size(int scc_id) {
    if (scc_vis[scc_id]) return scc_size[scc_id];
    scc_vis[scc_id] = true;
    for (int i: gscc[scc_id])
     scc_size[scc_id] += get_size(i);
    return scc_size[scc_id];
}

int main() {
    int n, m;
    scanf("%d%d", &n, &m);
    while (m--) {
        int a, b;
        scanf("%d%d", &a, &b);
        g[a].push_back(b);
        gt[b].push_back(a);
    }

    for (int i = 1; i <= n; i++)
     if (!vis[i])
     post_dfs(i);
    reverse(order.begin(), order.end());
    clear_vis();

    int id = 1;
    for (int i: order)
     if (!vis[i])
     scc_dfs(i, id++);
    
    // cerr << id << "\n";
    // for (int i = 1; i < id; i++) {
    //     cerr << scc[i] << " ";
    // }
    // cerr << "\n";
    // for (int i = 1; i < id; i++) {
    //     cerr << scc_size[i] << " ";
    // }
    // cerr << "\n";

    for (int i = 1; i <= n; i++)
     printf("%d\n", get_size(scc[i]) - 1);
}