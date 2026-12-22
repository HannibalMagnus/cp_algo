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
#define maxn 1'000
typedef tuple<int,int,int> tii;
typedef long long ll;
typedef long double ld;

int al, ar;

int dist[2 * maxn + 5][400];
bool vis[2 * maxn + 5][400];

vector <tuple <int, int, int> > g[2 * maxn + 5];

bool possible(int a1, int a2) {
    if (a1 < a2) {
        if (a1 + ar >= a2) return true;
        if (a1 + 360 - al <= a2) return true;
        return false;
    } else {
        if (a1 - al <= a2) return true;
        if (a1 + ar >= a2 + 360) return true;
        return false;
    }
}

void dijkstra(int start, int n, int d) {
    priority_queue <decrease(tii)> pq;
    for (int i = 0; i < 360; i++) pq.push({0, start, i});
    while (!pq.empty()) {
        auto [t, v, a] = pq.top();
        pq.pop();
        if (vis[v][a]) continue;
        if (v != 1) debug(t, v, a);
        if (v == d) pq.push({t, d + n, a});
        dist[v][a] = t;
        vis[v][a] = true;
        for (auto [i, ti, ai]: g[v])
         if (!vis[i][ai])
         if (possible(a, ai)) {
            pq.push({t + ti, i, ai});
            if (v != 1) debug(ti + t, i, ai);
        }
        debug();
    }
}

void solve() {
    int n, d;
    cin >> n >> d >> ar >> al;
    for (int i = 1; i <= n; i++) {
        int m;
        cin >> m;
        while (m--) {
            int v, t, a;
            cin >> v >> t >> a;
            g[i].push_back({v, t, a});
            g[i + n].push_back({v + n, t, a});
        }
    }
    dijkstra(1, n, d);
    int min_dist = inf;
    for (int i = 0; i < 360; i++)
     if (dist[n + 1][i] != 0)
     min_dist = min(dist[n + 1][i], min_dist);
    if (min_dist == inf) cout << "potwarz!\n";
    else cout << min_dist << "\n";
}

signed main() {
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
