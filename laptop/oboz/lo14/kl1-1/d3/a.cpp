#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int father[100005];
int depth[100005];

const int pointer_size = 20;
int jump_pointer[100005][pointer_size];
void set_pointer(int x) {
    jump_pointer[x][0] = father[x];
    for (int i = 1; i < pointer_size; i++) {
        jump_pointer[x][i] = jump_pointer[jump_pointer[x][i - 1]][i - 1];
    }
}

vector <int> graph[100005];
vector <int> sons[100005];
bool vis[100005];
void dfs(int v) {
    vis[v] = true;
    set_pointer(v);
    for (auto i: graph[v]) {
        if (!vis[i]) {
            father[i] = v;
            sons[v].push_back(i);
            depth[i] = depth[v] + 1;
            dfs(i);
        }
    }
}
void set_depth_fathers_pointers(int root = 1) {
    father[root] = root;
    depth[root] = 0;
    dfs(root);
}


int lca(int x, int y) {
    if (depth[x] > depth[y]) swap(x, y);
    // cerr << x << " " << y << " depth\n";
    for (int i = pointer_size - 1; i >= 0; i--) {
        // cerr << jump_pointer[y][i] << " ";
        if (depth[jump_pointer[y][i]] >= depth[x]) y = jump_pointer[y][i];
        // cerr << y << "\n";
    }
    // cerr << "lca depth equal " << depth[x] << " " << x << " " << y << "\n";
    if (x == y) return x;
    for (int i = pointer_size - 1; i >= 0; i--) {
        if (jump_pointer[x][i] != jump_pointer[y][i]) x = jump_pointer[x][i], y = jump_pointer[y][i];
    }
    return father[x];
}

int lazy[100005];
int global_mx = 0;
int go(int v = 1) {
    int mx = 0;
    for (auto i: sons[v]) mx = max(mx, go(i));
    global_mx = max({global_mx, mx + lazy[v], mx});
    return lazy[v] + mx;
}

int main() {
    //read data------------------------
    int n, k;
    scanf("%d%d", &n, &k);
    for (int i = 1; i < n; i++) {
        int a, b;
        scanf("%d%d", &a, &b);
        graph[a].push_back(b);
        graph[b].push_back(a);
    }
    //intialize data--------------------
    set_depth_fathers_pointers();
    //add lazy--------------------------
    while (k--) {
        int a, b;
        scanf("%d%d", &a, &b);
        int c = lca(a, b);
        lazy[a]++;
        lazy[b]++;
        lazy[c]--;
        if (c != father[c]) lazy[father[c]]--; 
    }
    //go--------------------------------
    go();
    // for (int i = 1; i <= n; i++) {
    //     cerr << lazy[i] << " ";
    // }
    printf("%d\n", global_mx);
}