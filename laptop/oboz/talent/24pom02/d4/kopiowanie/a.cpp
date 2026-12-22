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
#define maxn 3'000'000
typedef long long ll;
typedef long double ld;

vector <int> g[maxn + 5];
vector <int> children[maxn + 5];
pii forbidden_edge;

void make_tree(int v, int f = -1) {
    for (auto i: g[v]) 
     if (i != f) 
     if (pii(v, i) != forbidden_edge)
     if (pii(i, v) != forbidden_edge) {
        children[v].push_back(i);
        make_tree(i, v);
    }
}

int dp[maxn + 5];

int set_dp(int v) {
    vector <int> child_values;
    for (auto i: children[v]) child_values.push_back(set_dp(i));
    sort(all(child_values), greater<int>());
    int mx = 0;
    for (int i = 0; i < (int)children[v].size(); i++) mx = max(mx, child_values[i] + i + 1);
    return dp[v] = mx;
}

vector <int> path;
bool find_path(int v, int x, int f = -1) {
    if (v == x) {
        path.push_back(v);
        return true;
    }
    for (auto i: g[v])
     if (i != f)
     if (find_path(i, x, v)) {
        path.push_back(v);
        return true;
    }
    return false;
}

int check(int x, int a, int b, int n) {
    forbidden_edge = {path[x], path[x + 1]};
    for (int i = 1; i <= n; i++) children[i].clear();
    make_tree(a);
    make_tree(b);
    int dpa = set_dp(a), dpb = set_dp(b);
    debug(dpa, dpb, dpa - dpb, path[x], path[x + 1], x);
    return dpa - dpb;
}

int scr(int x, int a, int b, int n) {
    forbidden_edge = {path[x], path[x + 1]};
    for (int i = 1; i <= n; i++) children[i].clear();
    make_tree(a);
    make_tree(b);
    return max(set_dp(a), set_dp(b));
}

int bin_search(int a, int b, int n) {
    int l = 0, r = path.size() - 2;
    while (l < r) {
        int mid = (l + r) / 2;
        int x = check(mid, a, b, n);
        debug(l, r, mid, x);
        if (x == 0) return mid;
        else if (x < 0) l = mid + 1;
        else r = mid;
    }
    return l;
}

void solve() {
    int n, a, b;
    cin >> n >> a >> b;
    for (int i = 1; i <= n - 1; i++) {
        int x, y;
        cin >> x >> y;
        g[x].push_back(y);
        g[y].push_back(x);
    }
    find_path(b, a);
    debug(path);
    int x = bin_search(a, b, n);
    debug(x);
    int mn = inf;
    mn = min(mn, scr(x, a, b, n));
    if (x > 0) mn = min(mn, scr(x - 1, a, b, n));
    if (x + 1 < (int)path.size() - 1) mn = min(mn, scr(x + 1, a, b, n));
    cout << mn << "\n";
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
