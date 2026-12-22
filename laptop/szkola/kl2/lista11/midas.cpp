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
#define inf 2'000'000'000
#define llinf 8'000'000'000'000'000'000
#define mod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define eps 0.00000000001
#define all(x) x.begin(),x.end()
#define rev(x) x.rbegin(),x.rend()
#define decrease(x) x,vector<x>,greater<x>
#define maxn 1'000'000
typedef long long ll;
typedef long double ld;

pair <int, int> g[maxn + 5];
vector <int> size_costs[maxn + 5];
vector <int> size_costs2[maxn + 5];
vector <int> start;

void dfs(int v, int size = 0) {
    size_costs2[size].push_back(v);
    debug(v, size);
    auto [l, r] = g[v];
    if (l > 0) {
        if (size > 0) dfs(l, size + 1);
        else dfs(l, size);
    }
    if (r > 0) dfs(r, size + 1);
}

void dfs2(int v, int size = 0) {
    size_costs[size].push_back(v);
    auto [l, r] = g[v];
    if (r > 0) dfs2(r, size + 1);
    if (l > 0) {
        if (size > 0) dfs2(l, size + 1);
        else dfs2(l, size);
    }
}

void dfs3(int v) {
    start.push_back(v);
    if (g[v].first > 0) dfs3(g[v].first);
}

vector <int> costs1;
vector <int> costs2;
int rev_costs1[maxn + 5];
int rev_costs2[maxn + 5];
void make_costs(int n) {
    costs1.push_back(0);
    for (int i = 0; i <= n; i++) 
     for (auto j: size_costs[i])
     costs1.push_back(j);
    costs2.push_back(0);
    for (int i = n; i >= 0; i--)
     for (auto j: size_costs2[i])
     costs2.push_back(j);
    debug(costs1);
    debug(costs2);
    for (int i = 1; i <= n; i++) {
        debug(i, costs1[i], costs2[i]);
        rev_costs1[costs1[i]] = i;
        rev_costs2[costs2[i]] = i;
    }
}

bool check(int v, int u) {
    if (u == v) return true;
    if (rev_costs1[v] < rev_costs1[u] && rev_costs2[v] > rev_costs2[u]) return false;
    return true;
}

void solve() {
    int n, q;
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> g[i].first >> g[i].second;
    // dfs3(1);
    // for (auto i: start) dfs2(i);
    // for (auto i: start) dfs(i);
    dfs(1);
    dfs2(1);
    make_costs(n);
    cin >> q;
    while (q--) {
        int x, y;
        cin >> x >> y;
        cout << (check(x, y)? "TAK|" : "NIE|");
    }
    cout << "\n";
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
