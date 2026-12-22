#include <bits/stdc++.h>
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
//#define DEBUG
#ifdef DEBUG
#define fastio()
#define debug(x...) cerr << "[" #x "]: ", [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << '\n'
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
#endif
#ifdef LOCAL
#define asrt(x) if (!(x)) { cerr << "Assertion failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
#define asrt(x)
#endif
#define pii pair<int,int>
#define inf 1'000'000'000
#define llinf 2'000'000'000'000'000'000
#define mod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define eps 0.00000000001
#define all(x) x.begin(),x.end()
#define rev(x) x.rbegin(),x.rend()
#define decrease(x) x,vector<x>,greater<x>
#define bits(x) ((x==0)?0:32-__builtin_clz(x))
#define arrsize(x) (sizeof(x)/sizeof(x[0]))
#define maxn 2'000
typedef long long ll;
typedef long double ld;


int scc[maxn + 5];
bool visited[maxn + 5];
vector <int> post;
vector <queue<pii> > v;

int perm[maxn + 5];
vector <int> g[maxn + 5];
vector <int> rg[maxn + 5];
bool edge[maxn + 5][maxn + 5];
int deg[maxn + 5];

void parse(int a, int b, int c, int d, queue<pii> &q) {
    int diff = min(b - a, d - c);
    for (int i = 0; i <= diff; i++)
     q.push({a + i, c + i});
    if (b - a < d - c)
     q.push({0, 0});
    else
     q.push({-1, -1});
}

void make_graph() {
    for (auto &q: v) {
        auto [u1, u2] = q.front();
        if (u1 == 0) continue;
        u1 = perm[u1];
        u2 = perm[u2];
        if (edge[u1][u2]) continue;
        deg[u2]++;
        g[u1].push_back(u2);
        rg[u2].push_back(u1);
        edge[u1][u2] = true;
    }
}

void clear_graph(int n) {
    for (int i = 1; i <= n; i++) {
        for (int j: g[i]) edge[i][j] = 0;
        g[i].clear();
        rg[i].clear();
        deg[i] = 0;
    }
}

void post_dfs(int u) {
    visited[u] = true;
    for (int i: g[u])
     if (!visited[i])
     post_dfs(i);
    post.push_back(u);
}

void scc_dfs(int u, int x) {
    scc[u] = x;
    visited[u] = true;
    for (int i: rg[u])
     if (!visited[i])
     scc_dfs(i, x);
}

void make_scc(int n) {
    post.clear();
    for (int i = 1; i <= n; i++) visited[i] = false;
    for (int i = 1; i <= n; i++)
     if (!visited[i])
     post_dfs(i);
    post = {rev(post)};
    for (int i = 1; i <= n; i++) visited[i] = false;
    int cnt = 1;
    for (int i: post)
     if (!visited[i])
     scc_dfs(i, cnt++);
}

void update(int n) {
    clear_graph(n);
    for (auto &q: v) {
        while (true) {
            auto [u1, u2] = q.front();
            debug(u1, u2);
            if (u1 == -1) {
                cout << "Nie\n";
                exit(0);
            }
            if (u1 == 0) break;
            if (perm[u1] != perm[u2]) break;
            q.pop();
        }
        #ifdef DEBUG
        cerr << "\n";
        #endif
    }
    make_graph();
}

vector <int> topo_sort(int n) {
    queue <int> q;
    for (int i = 1; i <= n; i++)
     if (deg[i] == 0)
     q.push(i);
    vector <int> res;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        res.push_back(u);
        for (int i: g[u])
         if (--deg[i] == 0)
         q.push(i);
    }
    return res;
}

bool topo_good(int n) {
    for (int i = 1; i <= n; i++)
     if (deg[i] > 0)
     return false;
    return true;
}

void print(int n, vector <int> &order) {
    cout << "Tak\n";
    vector <int> r_order(n + 1);
    for (int i = 0; i < n; i++)
     r_order[order[i]] = i + 1;
    for (int i = 1; i <= n; i++) cout << r_order[perm[i]] << " ";
    cout << "\n";
    exit(0);
}

void solve() {
    int n, m;
    cin >> n >> m;
    v.resize(m);
    for (int i = 0; i < m; i++) {
        int a, b, c, d;
        cin >> a >> b >> c >> d;
        parse(a, b, c, d, v[i]);
    }
    for (int i = 1; i <= n; i++) perm[i] = scc[i] = i;
    for (int i = 1; i <= n + 2; i++) {
        update(n);
        #ifdef DEBUG
        cerr << "\nUpdated\n\n";
        #endif
        for (int j = 1; j <= n; j++) debug(scc[j], perm[j]);
        auto res = topo_sort(n);
        if (topo_good(n)) print(n, res);
        make_scc(n);
        for (int j = 1; j <= n; j++) perm[j] = scc[perm[j]];
    }
    auto res = topo_sort(n);
    // print(n, res);
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    // cin >> t;
    while (t--) solve();
}
