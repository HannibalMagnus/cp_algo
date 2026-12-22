#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <unordered_map>
#include <assert.h>
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/trie_policy.hpp>
//using namespace __gnu_pbds

using namespace std;

template<class A, class B>
ostream& operator<<(ostream& o, const pair<A, B>& p) {
    return o << '(' << p.first << ", " << p.second << ')';
}
template<class T>
auto operator<<(ostream& o, const T& x) -> decltype(x.end(), o) {
    o << '{';
    int i = 0;
    for (const auto& e : x) {
        o << (", ") + 2 * !i++ << e;
    }
    return o << '}';
}
//#define DEBUG
#ifdef DEBUG
#define fastio()
#define debug(x...) cerr << "[" #x "]: ", [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << '\n'
#define asrt(x) if (!(x)) { cerr << "Check failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
#define asrt(x)
#endif
#define pii pair<int,int>
#define inf 2'000'000'000
#define llinf 8'000'000'000'000'000'000
#define mod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define eps 0.00000000001
#define all(x) x.begin(),x.end()
#define maxn 100'000
typedef long long ll;
typedef long double ld;

vector <int> g[maxn + 5];
vector <int> children[maxn + 5];
int depth[maxn + 5];
int father[maxn + 5];
vector <int> back_edges[maxn + 5];
int highest_jump[maxn + 5];

bool visited[maxn + 5];
void dfs(int v) {
    highest_jump[v] = inf;
    visited[v] = true;
    for (auto i: g[v])
     if (i != father[v]) {
        if (!visited[i]) {
            father[i] = v;
            depth[i] = depth[v] + 1;
            children[v].push_back(i);
            dfs(i);
            highest_jump[v] = min(highest_jump[v], highest_jump[i]);
        } else if (depth[v] > depth[i]) {
            back_edges[v].push_back(i);
            highest_jump[v] = min(highest_jump[v], depth[i]);
        }
    }
}

bool check_if_art(int v) {
    for (int i: children[v])
     if (highest_jump[i] <= depth[v])
     return true;
    return false;
}

vector <int> articulation_points;
bool is_art[maxn + 5];

namespace on_component {
    vector <pii> edges;
    vector <int> g2[maxn + 5];
    bool visited[maxn + 5];
    vector <int> clear_vis;

    vector <int> cycle;
    int find_cycle(int v, int prev = -1) {
        debug(v);
        debug(g2[v]);
        visited[v] = true;
        clear_vis.push_back(v);
        int u;
        if (g2[v][0] == prev) u = g2[v][1];
        else u = g2[v][0];
        if (visited[u]) {
            cycle.push_back(u);
            return u;
        }
        int x = find_cycle(u, v);
        if (x > 0) cycle.push_back(v);
        if (x == v) return -1;
        if (x < 0) visited[v] = false;
        return x;
    }

    vector <int> path;
    void dfs(int v, int prev, int prev2 = -1) {
        path.push_back(v);
        int u;
        if (prev2 == -1) {
            if (g[v][0] == prev) u = g2[v][1];
            else u = g2[v][0];
        } else {
            if (g2[v][0] == prev || g2[v][0] == prev2) {
                if (g2[v][1] == prev || g2[v][1] == prev2) u = g2[v][2];
                else u = g2[v][1];
            } else {
                u = g2[v][0];
            }
        }
        if (visited[u]) {
            path.push_back(u);
            path.push_back(v);
            return;
        } else {
            dfs(u, v);
            path.push_back(v);
        }
    }

    bool solve() {
        debug(edges);
        if (edges.size() <= 1) return false;
        for (auto [a, b]: edges) {
            g2[a].push_back(b);
            g2[b].push_back(a);
        }
        find_cycle(edges[0].first);
        int start = -1;
        for (auto &i: cycle) 
         if (g2[i].size() > 2) {
            start = i;
            break;
        }
        if (start == -1) return false;
        int prev1 = -1, prev2 = -1;
        for (auto &i: g2[start]) {
            if (visited[i]) {
                prev2 = prev1;
                prev1 = i;
            }
            if (prev2 > 0) break;
        }
        dfs(start, prev1, prev2);
        int start2;
        for (int i = 0; i < (int)cycle.size(); i++)
         if (cycle[i] == start) {
            start2 = i;
            break;
        }
        int end = path.back();
        printf("%d %d\n", start, end);
        for (int i = start2; ;i++) {
            i %= cycle.size();
            printf("%d ", cycle[i]);
            if (i == end) break;
        }
        printf("\n");
        for (int i = start2; ;i--) {
            i = (i + cycle.size()) % cycle.size();
            printf("%d ", cycle[i]);
            if (i == end) break;
        }
        printf("\n");
        for (auto &i: path) printf("%d ", i);
        printf("\n");
        return true;
    }
    void clear() {
        for (auto [a, b]: edges) {
            g2[a].clear();
            g2[b].clear();
        }
        edges.clear();
        for (auto &i: clear_vis) visited[i] = false;
        clear_vis.clear();
    }
}

void make_component(int v, bool start = true, int mx_depth = -1) {
    if (start) mx_depth = depth[v];
    debug(v, children[v], back_edges[v], mx_depth);
    if (start || !is_art[v])
     for (auto i: children[v]) {
        on_component::edges.push_back({v, i});
        make_component(i, false, mx_depth);
    }
    for (auto &i: back_edges[v])
     if (depth[i] >= mx_depth) 
     on_component::edges.push_back({v, i});
}

void clear(int n) {
    for (int i = 1; i <= n; i++) {
        g[i].clear();
        children[i].clear();
        back_edges[i].clear();
        depth[i] = highest_jump[i] = father[i] = 0;
    }
}

void solve() {
    int n, m;
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= m; i++) {
        int a, b;
        scanf("%d%d", &a, &b);
        g[a].push_back(b);
        g[b].push_back(a);
    }
    for (int i = 1; i <= n; i++) {
        if (!visited[i]) dfs(i);
        if (check_if_art(i)) {
            is_art[i] = true;
            articulation_points.push_back(i);
        }
        // debug("------------------");
        // debug(i);
        // debug(children[i]);
        // debug(back_edges[i]);
        // debug(highest_jump[i]);
        debug(i, depth[i], is_art[i]);
        // debug(father[i]);
    }
    for (int &i: articulation_points) {
        make_component(i);
        bool b = on_component::solve();
        on_component::clear();
        if (b) {
            clear(n);
            return;
        }
    }
    printf("-1\n");
    clear(n);
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //scanf("%d", &t);
    while (t--) solve();
}
