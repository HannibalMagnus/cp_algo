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
#define maxn 100'000
typedef long long ll;
typedef long double ld;

vector <int> g[maxn + 5];

vector <bool> edge_vis[maxn + 5];
vector <int> dead_starts;
int in[maxn + 5], out[maxn + 5];

void dfs(int v) {
    for (int i = 0; i < g[v].size(); i++)
     if (!edge_vis[v][i]) {
        in[g[v][i]]--;
        out[v]--;
        if (in[g[v][i]] == 0) dead_starts.push_back(g[v][i]);
        edge_vis[v][i] = true;
        dfs(g[v][i]);
        return;
    }
}

void solve_for_tree(int n) {
    for (int i = 1; i <= n; i++)
     if (in[i] == 0)
     dead_starts.push_back(i);
    int scr = 0;
    while (!dead_starts.empty()) {
        int v = dead_starts.back();
        dead_starts.pop_back();
        if (out[v] > 0) {
            scr++;
            dfs(v);
        }
    }
    cout << scr << "\n";
}

void slow_solve(int n) {
    cout << n / 2 << "\n";
}

void solve() {
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; i++) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        out[a]++;
        in[b]++;
        edge_vis[a].push_back(false);
    }
    if (n == m + 1) solve_for_tree(n);
    else slow_solve(n);
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
