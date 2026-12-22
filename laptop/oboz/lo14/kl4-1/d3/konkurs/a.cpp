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
#define maxn 500'000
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

pii adj[maxn + 5];
vector <pii> swaps;

void swap_vertices(int a, int b) {
    int a_next = adj[a].first;
    if (a_next == b) a_next = adj[a].second;
    int b_next = adj[b].first;
    if (b_next == a) b_next = adj[b].second;
    // if (a_next == adj[a].first) adj[a].first = b_next;
    // else adj[a].second = b_next;
    // if (b_next == adj[b].first) adj[b].first = a_next;
    // else adj[b].second = a_next;
    auto swap_vertex = [&](int x, int y1, int y2) {
        if (adj[x].first == y1) adj[x].first = y2;
        else adj[x].second = y2;
    };
    swap_vertex(a, a_next, b_next);
    swap_vertex(b, b_next, a_next);
    if (a_next != -1) swap_vertex(a_next, a, b);
    if (b_next != -1) swap_vertex(b_next, b, a);
}

bool make_edge(int a, int b) {
    auto one_edge = [&](int a2, int b2) {
        auto [a2f, a2s] = adj[a2];
        if (a2f == b2 || a2s == b2) return true;
        if (a2f == -1) {
            adj[a2].first = b2;
            return true;
        }
        if (a2s == -1) {
            adj[a2].second = b2;
            return true;
        }
        return false;
    };
    return one_edge(a, b) && one_edge(b, a);
}

bool on_path[maxn + 5];
vector <vector <int> > paths;
// vector <vector <pii> > swaps2;

// int pos[maxn + 5];
// void reverse_path(vector <int> &path, vector <pii> &s) {
//     int n = path.size();
//     for (int i = 0; i < n; i++) pos[path[i]] = i;
//     s = {rev(s)};
//     for (auto [s1, s2]: s) {
//         int p1 = pos[s1];
//         int p2 = pos[s2];
//         debug(cyan, s1, s2, p1, p2);
//         asrt(abs(p2 - p1) == 1);
//         swap(path[p1], path[p2]);
//         swap(pos[s2], pos[s1]);
//         debug(orange, path);
//     }
//     if (path[0] > path.back()) reverse(all(path));
// }

void make_path(int v, int ind, int pre = -1) {
    paths[ind].push_back(v);
    on_path[v] = true;
    auto [adj1, adj2] = adj[v];
    for (int ad: {adj1, adj2})
     if (ad != -1 && ad != pre) {
        if (on_path[ad]) deb(ad);
        else make_path(ad, ind, v);
    }
}

void make_paths(int n) {
    int ind = 0;
    auto is_leaf = [&](int i) {return adj[i].first == -1 || adj[i].second == -1;};
    for (int i = 1; i <= n; i++)
     if (is_leaf(i) && !on_path[i]) {
        paths.push_back({});
        make_path(i, ind++);
    }
}

// void divide_swaps() {
//     swaps2.resize(paths.size());
//     for (auto [s1, s2]: swaps) {
//         // debug(orange, s1, s2, where[s1], where[s2]);
//         asrt(where[s1] == where[s2]);
//         swaps2[where[s1]].push_back({s1, s2});
//     }
// }

int ind_by_mn[maxn + 5];
vector <int> sort_paths(int n) {
    vector <int> res;
    for (int i = 0; i < (int)paths.size(); i++) {
        if (paths[i][0] > paths[i].back()) paths[i] = {rev(paths[i])};
        ind_by_mn[paths[i][0]] = i + 1;
    }
    for (int i = 1; i <= n; i++)
     if (ind_by_mn[i])
     for (auto j: paths[ind_by_mn[i] - 1])
     res.push_back(j);
    return res;
}

inline void solve() {
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; i++) adj[i] = {-1, -1};
    for (int i = 1; i <= m; i++) {
        int a, b;
        cin >> a >> b;
        // debug(orange, a, b, adj[a], adj[b]);
        if (!make_edge(a, b)) {
            cout << "Nie\n";
            return;
        }
        swap_vertices(a, b);
        // debug(cyan, adj[a], adj[b]);
        swaps.push_back({a, b});
    }
    // debug(blue, swaps);
    make_paths(n);
    for (auto p: paths) debug(violet, p);
    for (int i = 1; i <= n; i++)
     if (!on_path[i]) {
        cout << "Nie\n";
        return;
    }
    // divide_swaps();
    // for (auto s: swaps2) debug(yellow, s);
    // for (int i = 0; i < (int)paths.size(); i++) reverse_path(paths[i], swaps2[i]);
    for (auto p: paths) debug(green, p);
    auto v = sort_paths(n);
    cout << "Tak\n";
    for (auto i: v) cout << i << "\n";
}

signed main() {
    asrt(maxn + 0 != 0);
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}