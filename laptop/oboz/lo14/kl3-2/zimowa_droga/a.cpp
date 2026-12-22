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
#define red "\x1b[38;2;255;75;75m"
#define blue "\x1b[38;2;75;75;255m"
#define green "\x1b[38;2;75;255;75m"
#define gray "\x1b[38;2;140;140;140m"
#define cyan "\x1b[38;2;75;255;255m"
#define yellow "\x1b[38;2;255;255;75m"
#define violet "\x1b[38;2;155;30;255m"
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
#define mod 998'244'353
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
typedef long double ld;
int popcount(int x) {
    int scr = 0;
    while (x > 0) {
        scr += x & 1;
        x >>= 1;
    }
    return scr;
}

vector <int> g_rev[maxn + 5];
vector <tuple <int, int, int, int> > edges;

int deg_out[maxn + 5];
bool possible[maxn + 5];

void read_edges(int m) {
    for (int i = 0; i < m; i++) {
        int u, v, cost, gain;
        cin >> u >> v >> cost >> gain;
        g_rev[v].push_back(i);
        deg_out[u]++;
        edges.push_back({u, v, cost, gain});
    }
}

void decide_if_possible(int n) {
    queue <int> q;
    for (int i = 1; i <= n; i++) {
        if (deg_out[i] == 0) q.push(i);
        // deg_out[i] = deg_out[i];
        possible[i] = true;
    }
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        possible[v] = false;
        for (int i: g_rev[v]) {
            auto [u, v2, c, g2] = edges[i];
            deg_out[u]--;
            if (deg_out[u] == 0) q.push(u);
        }
    }
}

// (a, b) = e
// deg[a]--
// ans[a] min= ans[e]
// if deg[a]==0
//  for e' do a
//   (c, a) = e'
//   q.push(ans[a]-p_e',e')

bool visited[maxn + 5];
// int edge_dp[maxn + 5];
int dp[maxn + 5];
priority_queue <pii> pq;
void dijkstra() {
    while (!pq.empty()) {
        auto [cost, i] = pq.top();
        pq.pop();
        if (visited[i]) continue;
        visited[i] = true;
        auto [u, v, c, G] = edges[i];
        debug(yellow, cost, i, u, v, c, G);
        deg_out[u]--;
        dp[u] = min(dp[u], cost);
        debug(cyan, deg_out[u], dp[u], u);
        if (deg_out[u] == 0)
         for (int j: g_rev[u])
         if (!visited[j]) {
            auto [u2, v2, c2, G2] = edges[j];
            pq.push({dp[u] - G2, j}); // Let's go G2
            debug(green, dp[u] - G2, j);
        }
    }
}

void pre_dijkstra(int n, int m) {
    for (int i = 0; i < m; i++) {
        auto [u, v, c, G] = edges[i];
        if (possible[v]) pq.push({c, i});
    }
    for (int i = 1; i <= n; i++) dp[i] = inf;
}

int score(int u) {
    debug(violet, u);
    if (!possible[u]) return -1;
    return dp[u];
    // int scr = inf;
    // for (int i: g[u])
    //  scr = min(scr, edge_dp[i]);
    // return scr;
}

void solve() {
    int n, m;
    cin >> n >> m;
    read_edges(m);
    decide_if_possible(n);
    pre_dijkstra(n, m);
    dijkstra();
    for (int i = 1; i <= n; i++) cout << score(i) << " ";
    cout << "\n";
}

signed main() {
    if (maxn + 0 == 0) {
        cerr << "WARNING - maxn is undefined\n";
        cin.get();
    }
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
