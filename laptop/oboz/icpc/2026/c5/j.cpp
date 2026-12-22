#include <iostream>
#include <queue>
#include <chrono>
#include <random>
#include <unordered_map>
#include <iomanip>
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
#define maxn 100'000
// #define int long long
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

int weights[maxn + 5];
vector <int> G[maxn + 5];
int depth[maxn + 5];

vector <int> euler_tour;
int pos1[maxn + 5], pos2[maxn + 5];
void dfs(int v, int f = 0) {
    depth[v] = depth[f] + 1;
    euler_tour.push_back(v);
    pos1[v] = euler_tour.size();
    pos2[v] = pos1[v];
    #ifdef LOCAL
    int cnt = 0;
    for (int i: G[v]) cnt += i == f;
    if (cnt != 1) debug(green, v, f, G[v]);
    asrt(cnt + (v == 1) == 1);
    #endif
    for (int i: G[v])
     if (i != f) {
        dfs(i, v);
        euler_tour.push_back(v);
        pos2[v] = euler_tour.size();
    }
}

pii rmq[20][2 * maxn + 5];

void shuff(vector <int> &v) {
    for (int i = 1; i < v.size(); i++) swap(v[i], v[rand() % i + 1]);
}

void prep_rmq() {
    // for (int i = 1; i <= n; i++) {
    //     rmq[0][pos1[i]] = {depth[i], i};
    //     rmq[0][pos2[i]] = {depth[i], i};
    // }
    int n = euler_tour.size();
    for (int i = 0; i < n; i++) rmq[0][i + 1] = {depth[euler_tour[i]], euler_tour[i]};
    for (int j = 1; j < 20; j++) {
        for (int i = 1; i <= n; i++) {
            int i2 = i + (1 << (j - 1));
            if (i2 > n) rmq[j][i] = rmq[j - 1][i];
            else rmq[j][i] = min(rmq[j-1][i], rmq[j-1][i2]);
        }
    }
}

inline pii get_rmq(int l, int r) {
    static int ord, l2;
    ord = bits(r - l + 1) - 1;
    return min(rmq[ord][l], rmq[ord][r - (1 << ord) + 1]);
}

// inline int lca(int &v1, int &v2) {
//     int res = get_rmq(min(pos1[v1], pos1[v2]), max(pos2[v1], pos2[v2])).second;
//     return res;
// }

inline void solve() {
    srand(chrono::high_resolution_clock::now().time_since_epoch().count());
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; i++) cin >> weights[i];
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    for (int i = 1; i <= n; i++) shuff(G[i]);
    dfs(1);
    debug(green, euler_tour.size());
    prep_rmq();
    // for (int i = 1; i <= 2 * n; i++) debug(blue, i, rmq[0][i]);
    vector <int> va, vb;
    ll scr = 0;
    while (q--) {
        static int t, v;
        cin >> t >> v;
        // debug(yellow, t, v);
        // debug(green, va);
        // debug(green, vb);
        
        if (t == 1) {
            // for (int &i: vb) scr += weights[lca(i, v)]
            for (int &i: vb) scr += weights[get_rmq(min(pos1[v], pos1[i]), max(pos2[v], pos2[i])).second];
            va.push_back(v);
        } else {
            // for (int &i: va) scr += weights[lca(i, v)];
            for (int &i: va) scr += weights[get_rmq(min(pos1[v], pos1[i]), max(pos2[v], pos2[i])).second];
            vb.push_back(v);
        }
        cout << scr << "\n";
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
