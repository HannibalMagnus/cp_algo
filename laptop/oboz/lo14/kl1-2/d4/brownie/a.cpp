#include <iostream>
#include <vector>
#include <algorithm>
#define inf 2000000000
const int maxn = 300005;

using namespace std; 

const int base = 1 << 20;
class Tree {
    int T[base << 1];
    public:
    void update (int x, int value) {
        x += base;
        T[x] = value;
        while (x > 0) {
            x >>= 1;
            T[x] = max(T[2 * x], T[2 * x + 1]);
        }
    }
    int query(int a, int b) {
        a += base, b += base;
        int mx = 0;
        while (a <= b) {
            mx = max({mx, T[a], T[b]});
            a = (a + 1) >> 1;
            b = (b - 1) >> 1;
        }
        return mx;
    }
    void print_arr(int n) {
        for (int i = base + 1; i <= base + n; i++) {
            cerr << T[i] << " ";
        }
        cerr << "\n";
    }
};

vector <int> g[maxn];
bool visited[maxn];
vector <int> path;
bool used[maxn];
int father[maxn];
bool path_done = false;

int dp[maxn];
void set_dp(int x) {
    cerr << x << "`";
    if (dp[x] != 0) return;
    used[x] = true;
    vector <int> children = {0};
    for (int i: g[x]) {
        if (!visited[i]) {
            visited[i] = true;
            set_dp(i);
        }
        if (father[x] != i) {
            children.push_back(dp[i]);
            if (father[i] == 0) father[i] = x;
        }
    }
    sort(children.begin(), children.end(), greater<int>());
    for (int i = 0; i < children.size(); i++) {
        children[i] += i + 1;
    }
    sort(children.begin(), children.end(), greater<int>());
    dp[x] = children[0];
    used[x] = false;
    cerr << x << "``";
}

bool dfs(int x, int dest) {
    cerr << x << "'";
    used[x] = true;
    visited[x] = true;
    bool b = false;
    for (auto i: g[x]) {
        if (!visited[i]) {
            b = b || dfs(i, dest);
        }
        if (father[i] == 0) father[i] = x;
    }
    if (x == dest) {
        cerr << x << "''";
        if (!path_done) path.push_back(x);
        return true;
    }
    if (!b) {
        set_dp(x);
        used[x] = false;
        // visited[x] = false;
    } else {
        if (!path_done) path.push_back(x);
    }
    cerr << x << "''";
    return b;
}

Tree tx, ty;

int main() {
    int n, x, y;
    scanf("%d%d%d", &n, &x, &y);
    for (int i = 1; i <= n - 1; i++) {
        int a, b;
        scanf("%d%d", &a, &b);
        g[a].push_back(b);
        g[b].push_back(a);
    }
    dfs(x, y);
    path_done = true;
    // dfs(y, x);
    for (int i = 1; i <= n; i++) cerr << father[i] << " ";
    cerr << "\n";
    for (auto i: g[x])
     if (!used[i])
    set_dp(i);
    cerr << "\n";
    for (int i = 1; i <= n; i++) cerr << dp[i] << " ";
    cerr << "\n";
    reverse(path.begin(), path.end());
    // for (auto d: path) cerr << d << " ";
    for (int i = 0; i < path.size(); i++) {
        int mx = 0;
        for (auto v: g[path[i]]) mx = max(mx, dp[v]);
        tx.update(i, mx + i);
        ty.update(i, mx + path.size() - 1 - i);
        cerr << path[i] << " " << mx << " " << mx + i << " " << mx + path.size() - 1 - i << "\n";
    }
    int mn = inf;
    for (int i = 0; i < path.size() - 1; i++) {
        int x_cost = tx.query(0, i);
        int y_cost = ty.query(i + 1, path.size() - 1);
        mn = min(mn, x_cost + y_cost);
    }
    printf("%d\n", mn);
    return 0;
}