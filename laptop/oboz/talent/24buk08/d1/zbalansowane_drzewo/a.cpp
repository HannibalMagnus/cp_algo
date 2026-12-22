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
#define asrt(x) if (!(x)) { cerr << "Assertion failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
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
typedef long long ll;
typedef long double ld;

int indepth[maxn + 5];
int indepth2[maxn + 5];
int sizee[maxn + 5];
int to_cut[maxn + 5];
vector <int> child[maxn + 5];
vector <int> g[maxn + 5];

void rooter(int v, int f = -1) {
    for (int i: g[v])
     if (i != f) {
        child[v].push_back(i);
        rooter(i, v);
    }
}

void sizer(int v) {
    sizee[v] = 1;
    indepth[v] = 1;
    for (int i: child[v]) {
        sizer(i);
        indepth[v] = max(indepth[v], indepth[i] + 1);
        sizee[v] += sizee[i];
    }
    debug(v, sizee[v], indepth[v]);
}

// pii cutter(int v, int c = 0) {
//     if (indepth[v] <= c) return {sizee[v], 0};
//     if (child[v].size() == 0) return {0, 1};
//     if (child[v].size() == 1) {
//         auto res = cutter(child[v][0], c);
//         res.second += 1;
//         debug(v, res);
//         return res;
//     }
//     if (indepth[child[v][0]] > indepth[child[v][1]]) swap(child[v][0], child[v][1]);
//     auto res = cutter(child[v][0], c);
//     auto res2 = cutter(child[v][1], c + max(0, indepth[child[v][1]] - res.second - 1));
//     debug(v, res, res2, c);
//     return {res.first + res2.first, max(res.second, res2.second) + 1};
// }

int pre_cutter(int v) {
    if (child[v].size() == 0) return indepth2[v] = 1;
    // if (child[v].size() == 1) return indepth2[v] = pre_cutter(child[v][0]) + 1;
    if (child[v].size() == 1) {
        indepth2[v] = pre_cutter(child[v][0]) + 1;
        to_cut[v] = max(indepth2[v] - 2, 0);
        return indepth2[v] -= to_cut[v];
    }
    // if (indepth[child[v][0]] > indepth[child[v][1]]) swap(child[v][0], child[v][1]);
    auto [a, b] = pii(pre_cutter(child[v][0]), pre_cutter(child[v][1]));
    if (abs(a - b) <= 1) return indepth2[v] = max(a, b) + 1;
    to_cut[v] = abs(a - b) - 1;
    return indepth2[v] = min(a, b) + 2;
}

int cutter(int v, int c = 0) {
    debug(v, c, to_cut[v]);
    if (indepth2[v] <= c) return sizee[v];
    c += to_cut[v];
    if (child[v].size() == 0) return 0;
    if (child[v].size() == 1) return cutter(child[v][0], c);
    if (indepth2[child[v][0]] > indepth2[child[v][1]]) swap(child[v][1], child[v][0]);
    return cutter(child[v][1], c) + cutter(child[v][0], max(0, c - (indepth2[child[v][1]] - indepth2[child[v][0]]) ));
    // if (indepth[v] == c) return {sizee[v], 0};
    // if (indepth[v] < c) return {0, c};
    // if (child[v].size() == 0) return {0, 0};
    // if (child[v].size() == 1) {
    //     auto [a, b] = cutter(child[v][0], c);
    // }
}

void solve() {
    int n;
    cin >> n;
    for (int i = 1; i < n; i++) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    rooter(1);
    sizer(1);
    pre_cutter(1);
    cout << cutter(1) << "\n";
    for (int i = 1; i <= n; i++) debug(i, to_cut[i], indepth2[i]);
    for (int i = 1; i <= n; i++) {
        sizee[i] = indepth[i] = indepth2[i] = to_cut[i] = 0;
        child[i].clear();
        g[i].clear();
    }
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    cin >> t;
    while (t--) solve();
}
