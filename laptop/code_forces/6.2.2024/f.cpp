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
//#define DEBUG
#ifdef DEBUG
#define fastio()
#define debug(x...) cerr << "[" #x "]: ", [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << '\n'
#define asrt(x) if (!(x)) { cerr << "Check failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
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
#define decrease(x) x,vector<x>,greater<x>
#define maxn 200'000
typedef long long ll;
typedef long double ld;

int unifind[maxn + 5];
int largness[maxn + 5];

int find(int x) {return (unifind[x] == x)? x : unifind[x] = find(unifind[x]);}
void uni(int a, int b) {
    if (largness[find(a)] < largness[find(b)]) swap(a, b);
    largness[find(a)] += largness[find(b)];
    unifind[find(b)] = find(a);
}
void setup(int n) {
    for (int i = 0; i <= n; i++) {
        unifind[i] = i;
        largness[i] = 1;
    }
}

vector <pii> g[maxn + 5];

vector <int> res;

int dfs(int v, int d, int f = -1) {
    if (v == d) {
        res.push_back(v);
        return 1;
    }
    for (auto [i, val]: g[v])
     if (i != f) {
        auto x = dfs(i, d, v);
        if (x > 0) {
            res.push_back(v);
            return x + 1;
        }
    }
    return 0;
}

void solve() {
    int n, m;
    cin >> n >> m;
    setup(n);
    vector <tuple <int, int, int> > e;
    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        e.push_back({-w, u, v});
    }
    pii scr;
    int val;
    sort(all(e));
    for (auto [w, v, u]: e) {
        if (find(u) == find(v)) {
            // auto [x, c] = dfs(u, v);
            // cout << c << " " << x << "\n";
            // for (auto i: res) cout << i << " ";
            // cout << "\n";
            scr = {u, v};
            val = -w;
        } else {
            uni(u, v);
            g[u].push_back({v, w});
            g[v].push_back({u, w});
        }
    }
    int s = dfs(scr.first, scr.second);
    cout << val << " " << s << "\n";
    for (auto i: res) cout << i << " ";
    cout << "\n";
    res.clear();
    for (int i = 1; i <= n; i++) {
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
