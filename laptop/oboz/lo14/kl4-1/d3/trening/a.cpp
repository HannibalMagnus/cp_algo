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
#define maxn 1000
#define maxm 100'000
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

int n_matrix[maxn + 5][maxn + 5];

vector <pii> G[maxn + 5];
vector <pii> edges;

int green_deg_in[2 * maxm + 5];

vector <int> green_edges(int a, int b) {
    vector <int> res;
    // debug(green, a, b, G[b]);
    for (auto [c, j]: G[b])
     if (!n_matrix[a][c])
     res.push_back(j);
    return res;
}

void make_green_degs() {
    for (int i = 0; i < (int)edges.size(); i++) {
        auto [a, b] = edges[i];
        auto vj = green_edges(a, b);
        // debug(cyan, i, edges[i], vj);
        for (auto j: vj) {
            // debug(yellow, edges[j]);
            green_deg_in[j]++;
        }
    }
}

void topo_sort() {
    int m = edges.size();
    queue <int> q;
    for (int i = 0; i < m; i++) 
     if (green_deg_in[i] == 0)
     q.push(i);
    while (!q.empty()) {
        int x = q.front();
        q.pop();
        auto v = green_edges(edges[x].first, edges[x].second);
        debug(orange, x);
        for (int i: v)
         if (--green_deg_in[i] == 0)
         q.push(i);
    }
}

bool visited[maxm + 5];
vector <int> path;
int dfs(int v) {
    visited[v] = true;
    for (int i: green_edges(edges[v].first, edges[v].second)) {
        if (visited[i]) {
            path.push_back(v);
            return i;
        }
        int x = dfs(i);
        if (x > -1) path.push_back(i);
        if (x == v) return -2;
        if (x != -1) return x;
    }
    return -1;
}


vector <int> find_big_cycle() {
    int m = edges.size();
    for (int i = 0; i < m; i++)
     if (green_deg_in[i]) {
        dfs(i);
        vector <int> res;
        for (int p: path) res.push_back(edges[p].first);
        debug(violet, i, res);
        return res;
    }
    return {};
}

int ind[maxn + 5];
vector <int> find_res(vector <int> big_cycle) {
    if (big_cycle.size() == 0) return {};
    int k = big_cycle.size();
    for (int i = 0; i < k; i++) ind[big_cycle[i]] = i + 1;
    auto cost = [&](int a, int b) {
        if (a == 0 || b == 0) return (int)inf;
        return min(abs(b - a), k - abs(b - a));
    };
    vector <pair <int, pii> > e;
    for (auto [a, b]: edges) e.push_back({cost(ind[a], ind[b]), {ind[a], ind[b]}});
    sort(all(e));
    if (e[0].first == inf) return big_cycle;
    auto [a, b] = e[0].second;
    if (b < a) swap(a, b);
    int start = a - 1, end = b - 1;
    if (b - a > k / 2) swap(start, end);
    vector <int> res;
    while (start != end) {
        res.push_back(big_cycle[start]);
        start = (start + 1) % k;
    }
    res.push_back(big_cycle[end]);
    return res;
}

inline void solve() {
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        G[a].push_back({b, i * 2});
        G[b].push_back({a, i * 2 + 1});
        edges.push_back({a, b});
        edges.push_back({b, a});
        n_matrix[a][b] = i * 2 + 1;
        n_matrix[b][a] = i * 2 + 2;
    }
    debug(cyan, edges);
    for (int i = 1; i <= n; i++) n_matrix[i][i] = 2 * n * n + i;
    make_green_degs();
    for (int i = 0; i < m; i++) debug(green, edges[i], green_deg_in[i]);
    topo_sort();
    auto v = find_res(find_big_cycle());
    if (v.size() == 0) cout << "No\n";
    else {
        for (auto i: v) cout << i << "\n";
    }
}

signed main() {
    asrt(maxn + 0 != 0);
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
