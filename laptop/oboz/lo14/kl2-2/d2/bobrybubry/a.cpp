#include <iostream>
#include <cmath>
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
#define maxn 100'000
typedef long long ll;
typedef long double ld;

pair <int, int> lairs[maxn + 5];
vector <int> g[maxn + 5];
int color[maxn + 5];

inline ll dist(int i, int j) {
    ll dx = lairs[i].first - lairs[j].first;
    ll dy = lairs[j].second - lairs[i].second;
    return dx*dx + dy*dy;
}

inline bool dfs(int v) {
    bool b = true;
    for (auto i: g[v]) {
        if (color[i] == color[v]) return false;
        if (color[i] == 0) {
            color[i] = -color[v];
            b &= dfs(i);
        }
    }
    return b;
}

inline bool check(ll d, int n) {
    unordered_map <int, unordered_map <int, vector<int> > > buckets;
    for (int i = 1; i <= n; i++) {
        auto [x, y] = lairs[i];
        buckets[(sqrtl(2) * x) / sqrtl(d)][(sqrtl(2) * y) / sqrtl(d)].push_back(i);
    }
    for (int i = 1; i <= n; i++) {
        color[i] = 0;
        g[i].clear();
    }
    for (auto [x, mp]: buckets)
     for (auto [y, v]: mp) {
        if (v.size() >= 3) return false;
        vector <int> diff = {-2, -1, 0, 1, 2};
        for (int i: v)
         for (int dx: diff)
         for (int dy: diff)
         for (auto j: buckets[x + dx][y + dy])
         if (i != j)
         if (dist(i, j) < d)
         g[i].push_back(j);
    }
    for (int i = 1; i <= n; i++)
     if (color[i] == 0) {
        color[i] = 1;
        if (!dfs(i)) return false;
    }
    return true;
}

inline ll bs(int n) {
    ll l = 1, r = llinf;
    while (l < r) {
        ll mid = (l + r + 1) / 2;
        if (check(mid, n)) l = mid;
        else r = mid - 1;
    }
    check(l, n);
    return l;
}

inline void solve() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> lairs[i].first >> lairs[i].second;
    ll mn = bs(n);
    vector <int> bobr, bubr;
    for (int i = 1; i <= n; i++) {
        if (color[i] == 1) bobr.push_back(i);
        else bubr.push_back(i);
    }
    cout << mn << "\n";
    cout << bobr.size() << " ";
    for (auto i: bobr) cout << i << " ";
    cout << "\n";
    cout << bubr.size() << " ";
    for (auto i: bubr) cout << i << " ";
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
