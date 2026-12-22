#include <iostream>
#include <algorithm>
#include <vector>
#include <assert.h>
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/trie_policy.hpp>
//using namespace __gnu_pbds

using namespace std;

template<class A, class B>
ostream& operator<<(ostream& o, const pair<A, B>& p) {
    return o << '(' << p.first << ", " << p.second << ')';
}
template<class A, class B, class C>
ostream& operator<<(ostream& o, const tuple<A, B, C>& t) {
    return o << '(' << get<0>(t) << ", " << get<1>(t) << ", " << get<2>(t) << ')';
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
auto operator<<(ostream& o, const string& s) -> decltype(o) {
    for (const auto& e : s) {
        o << e;
    }
    return o;
}
#define red "\x1b[38;2;255;75;75m"
#define blue "\x1b[38;2;75;75;255m"
#define green "\x1b[38;2;75;255;75m"
#define gray "\x1b[38;2;140;140;140m"
#define cyan "\x1b[38;2;75;255;255m"
#define yellow "\x1b[38;2;255;255;75m"
#define violet "\x1b[38;2;190;100;255m"
#define orange "\x1b[38;2;255;180;50m"
#define reset "\x1b[0m"
#define bold "\x1b[1m"
#define underline "\x1b[4m"
#define italic "\x1b[3m"
#define strikethrough "\x1b[9m"
#define invert "\x1b[7m"
//#define DEBUG
#ifdef DEBUG
#define fastio()
#define deb(x...) cerr << "[" #x "]: ", [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << reset << "\n"
#define debug(c, x...) cerr << "[" #x "]: " << c, [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << reset << "\n"
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define deb(...)
#define debug(...)
#endif
#ifdef LOCAL
#define asrt(x) if (!(x)) { cerr << red << bold << "Assertion failed: " << reset << italic << #x << reset << " in line " << __LINE__ << endl; exit(1); }
#else
#define asrt(x)
#endif
#define pii pair<int,int>
#define inf 1'000'000'000
#define llinf 2'000'000'000'000'000'000
#define ntmod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define eps 0.00000000001
#define all(x) x.begin(),x.end()
#define rev(x) x.rbegin(),x.rend()
#define decrease(x) x,vector<x>,greater<x>
#define bits(x) ((x==0)?0:32-__builtin_clz(x))
#define arrsize(x) (sizeof(x)/sizeof(x[0]))
#define maxn 200'000
#define int long long
typedef long long ll;
typedef long double ld;
inline int popcount(int x) {
    static int scr;
    scr = 0;
    while (x > 0) {
        scr += x & 1;
        x >>= 1;
    }
    return scr;
}

vector <pii> G[maxn + 5];

int repr[maxn + 5];
int sum[maxn + 5];
void dfs(int v, int f = -1) {
    for (auto [i, d]: G[v])
     if (d > 1)
     if (i != f) {
        repr[i] = repr[v];
        sum[repr[v]] += d/2;
        dfs(i, v);
    }
}

vector <int> G2[maxn + 5];

int sum_to_root[maxn + 5], sum_to_root2[maxn + 5];

void sum_dfs2(int v, int f = -1) {
    sum_to_root2[v] += sum[v];
    for (int i: G2[v])
     if (i != f) {
        sum_to_root2[i] = sum_to_root2[v];
        sum_dfs2(i, v);
    }
}

void sum_dfs1(int v, int f = -1) {
    for (auto [i, d]: G[v])
     if (i != f) {
        sum_to_root[i] = sum_to_root[v] + !(d & 1);
        sum_dfs1(i, v);
    }
}

int depth[maxn + 5], depth2[maxn + 5];
int jp[maxn + 5][20];
int jp2[maxn + 5][20];
void set_depth(int v, int f = -1) {
    debug(yellow, v, f);
    for (auto [i, d]: G[v])
     if (i != f) {
        debug(green, i, v, depth[v]);
        depth[i] = depth[v] + 1;
        jp[i][0] = v;
        set_depth(i, v);
    }
}
void set_depth2(int v, int f = -1) {
    for (auto i: G2[v])
     if (i != f) {
        depth2[i] = depth2[v] + 1;
        jp2[i][0] = v;
        set_depth2(i, v);
    }
}

void make_jp(int n) {
    for (int i = 1; i < 20; i++)
     for (int j = 1; j <= n; j++)
     jp[j][i] = jp[jp[j][i-1]][i-1];
}
void make_jp2(int n) {
    for (int i = 1; i < 20; i++)
     for (int j = 1; j <= n; j++)
     if (repr[j] == j)
     jp2[j][i] = jp2[jp2[j][i-1]][i-1];
}

int lca(int a, int b) {
    debug(red, a, b, depth[a], depth[b]);
    if (depth[a] < depth[b]) swap(a, b);
    for (int i = 19; i >= 0; i--) {
        if (depth[jp[a][i]] >= depth[b]) a = jp[a][i];
    }
    debug(orange, a, b);
    for (int i = 19; i >= 0; i--) {
        if (jp[a][i] != jp[b][i]) {
            a = jp[a][i];
            b = jp[b][i];
        }
    }
    debug(orange, a, b);
    if (a != b) return jp[a][0];
    return a;
}
int lca2(int a, int b) {
    if (depth2[a] < depth2[b]) swap(a, b);
    for (int i = 19; i >= 0; i--) {
        if (depth2[jp2[a][i]] >= depth2[b]) a = jp2[a][i];
    }
    for (int i = 19; i >= 0; i--) {
        if (jp2[a][i] != jp2[b][i]) {
            a = jp2[a][i];
            b = jp2[b][i];
        }
    }
    if (a != b) return jp2[a][0];
    return a;
}

int res(int a, int b) {
    int a2 = repr[a], b2 = repr[b];
    int lc1 = lca(a, b), lc2 = lca2(a2, b2);
    int scr = sum_to_root2[a2] + sum_to_root2[b2] - 2 * sum_to_root2[lc2] + sum[lc2];
    int gain = depth[a] + depth[b] - 2 * depth[lc1];
    int loss = sum_to_root[a] + sum_to_root[b] - 2 * sum_to_root[lc1];
    debug(green, a, b);
    debug(violet, a2, b2, lc1, lc2);
    debug(yellow, scr, gain, loss);
    return 2 * scr + gain - 2 * loss;
}

inline void solve() {
    int n, q;
    cin >> n >> q;
    for (int i = 1; i < n; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        G[u].push_back({v, w});
        G[v].push_back({u, w});
    }
    for (int i = 1; i <= n; i++) {
        if (repr[i] == 0) {
            repr[i] = i;
            dfs(i);
            debug(blue, i, sum[i]);
        }
        debug(cyan, i, repr[i]);
    }
    for (int i = 1; i <= n; i++)
     for (auto [j, d]: G[i]) 
     if (repr[i] != repr[j]) {
        // debug(red, i, j);
        G2[repr[i]].push_back(repr[j]);
    }
    sum_dfs1(1);
    sum_dfs2(repr[1]);
    set_depth(1);
    set_depth2(repr[1]);
    jp[1][0] = 1;
    for (int i = 1; i <= n; i++) debug(violet, i, jp[i][0], depth[i]);
    jp2[repr[1]][0] = repr[1];
    make_jp(n);
    make_jp2(n);
    for (int i = 1; i <= q; i++) {
        static int a, b;
        cin >> a >> b;
        cout << res(a, b) << "\n";
    }
}

signed main() {
    // asrt(maxn + 0 != 0);
    // if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
