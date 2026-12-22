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
#define maxq 300'000
typedef long long ll;
typedef long double ld;

vector <tuple <int, int, int> > events;

//subtask 1 -----------------------------------------------------------------------------------------

namespace subtask1 {
    int g[maxn + 5];

    vector <int> paths[maxq + 5];
    void dfs(int v, int child) {
        paths[child].push_back(v);
        if (g[v] != 0 && g[v] != v) dfs(g[v], child);
    }   
    void solve(int n) {
        n = n;
        int i = 1;
        for (auto [type, x, y]: events) {
            if (type == 1) g[x] = y;
            if (type == 2) dfs(x, i++);
            if (type == 3) {
                bool b = false;
                for (int v: paths[y]) 
                if (v == x)
                b = true;
                printf(b? "TAK\n" : "NIE\n");
            }
        }
    }   
}

//subtask 2 -----------------------------------------------------------------------------------------

namespace subtask2 {
    int father[maxn + 5];
    vector <int> children[maxn + 5];

    const int jumps = 23;
    int jump_pointer[maxn + 5][jumps];
    bool pointer_made[maxn + 5];
    void make_pointer(int v) {
        if (pointer_made[v]) return;
        if (!pointer_made[father[v]] && v != father[v]) make_pointer(father[v]);
        pointer_made[v] = true;
        jump_pointer[v][0] = father[v];
        for (int i = 1; i < jumps; i++) jump_pointer[v][i] = jump_pointer[jump_pointer[v][i - 1]][i - 1];
    }

    int unifind[maxn + 5];
    int find(int x) {return (unifind[x] == x)? x : unifind[x] = find(unifind[x]);}
    void uni(int a, int b) {unifind[find(a)] = find(b);}

    int depth[maxn + 5];
    void make_depth(int v, int d = 1) {
        depth[v] = d;
        for (int i: children[v]) make_depth(i, d + 1);
    }

    int lca(int a, int b) {
        if (depth[a] < depth[b]) swap(a, b);
        for (int i = jumps - 1; i >= 0; i--)
         if (depth[jump_pointer[a][i]] >= depth[b])
         a = jump_pointer[a][i];
        if (a == b) return a;
        for (int i = jumps - 1; i >= 0; i--)
         if (jump_pointer[a][i] != jump_pointer[b][i]) {
            a = jump_pointer[a][i];
            b = jump_pointer[b][i];
        }
        return father[a];
    }

    vector <int> children_start = {-1};

    void solve(int n) {
        for (int i = 1; i <= n; i++) unifind[i] = father[i] = i;
        for (auto [type, x, y]: events) {
            if (type != 1) break;
            father[x] = y;
            children[y].push_back(x);
            uni(x, y);
        }
        for (int i = 1; i <= n; i++) {
            make_pointer(i);
            if (father[i] == i) make_depth(i);
            debug(jump_pointer[i][0], jump_pointer[i][1], jump_pointer[i][2], jump_pointer[i][3]);
            debug(depth[i]);
        }
        for (auto [type, x, y]: events) {
            if (type == 2) children_start.push_back(x);
            if (type == 3) {
                debug(x, children_start[y], lca(x, children_start[y]));
                // printf((find(x) == find(children_start[y]))? "NIE\n" : (lca(x, children_start[y]) == x)? "TAK\n" : "NIE\n");
                y = children_start[y];
                if (find(x) != find(y)) printf("NIE\n");
                else printf((lca(x, y) == x)? "TAK\n" : "NIE\n");
            }
        }
    }
}



//subtask 3 ----------------------------------------------------------------------------------------

namespace subtask3 {
    int unifind[maxn + 5];
    void generate(int n) {for (int i = 1; i <= n; i++) unifind[i] = i;}

    int find(int x) {return (unifind[x] == x)? x : unifind[x] = find(unifind[x]);}
    void uni(int a, int b) {unifind[find(a)] = find(b);}

    vector <int> children_start = {-1};

    void solve(int n) {
        generate(n);
        for (auto [type, x, y]: events) {
            if (type == 1) uni(x, y);
            if (type == 2) children_start.push_back(x);
            if (type == 3) printf((find(x) == find(children_start[y]))? "TAK\n" : "NIE\n");
        }
    }   
}



void solve() {
    int n, q;
    scanf("%d%d", &n, &q);
    bool b1 = false, b2 = true;
    for (int i = 1; i <= q; i++) {
        int type, x, y;
        scanf("%d%d", &type, &x);
        if (type == 2) y = -1, b1 = true;
        else scanf("%d", &y);
        if (type == 1) b2 = !b1;
        events.push_back({type, x, y});
    }
    if (n <= 1000) subtask1::solve(n);
    else if (b2) subtask2::solve(n);
    else subtask3::solve(n);
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    while (t--) solve();
}