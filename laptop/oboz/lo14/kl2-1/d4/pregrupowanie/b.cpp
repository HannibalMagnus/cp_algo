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
#define maxn 1'000'000
typedef long long ll;
typedef long double ld;

vector <int> g[maxn + 5];
vector <pii> edges;
int colour[maxn + 5];

inline void clear(int n) {
    for (int i = 1; i <= n; i++) {
        colour[i] = 0;
        g[i].clear();
    }
    edges.clear();
}

pair<int,int> bad_edge;
inline bool dfs(int v) {
    if (colour[v] == 0) colour[v] = 1;
    for (int i: g[v])
     if (bad_edge != make_pair(v, i) && bad_edge != make_pair(i, v)) {
        if (colour[i] == 0) {
            colour[i] = -colour[v];
            if (!dfs(i)) {
                debug("bad", v);
                return false;
            }
        }
        if (colour[i] == colour[v]) {
            debug("bad", v);
            return false;
        }
    }
    debug("out", v);
    return true;
}

inline bool check(int n, pii forbidden_edge = {-1, -1}) {
    for (int i = 1; i <= n; i++)
     if (colour[i] == 0) {
        bad_edge = forbidden_edge;
        if (!dfs(i)) return false;
    }
    return true;
}

void solve() {
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; i++) {
        static int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
        edges.push_back({a, b});
    }
    if (check(n)) {
        cout << "NIE\n";
        clear(n);
        return;
    }
    int scr = 0;
    for (int i = 0; i < m; i++) {
        for (int j = 1; j <= n; j++) colour[j] = 0;
        scr += check(n, edges[i]);
    }
    cout << scr << "\n";
    clear(n);
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    cin >> t;
    while (t--) solve();
}
