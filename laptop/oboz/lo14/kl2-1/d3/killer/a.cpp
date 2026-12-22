#include <iostream>
#include <algorithm>
#include <vector>
#include <set>
#include <queue>
#include <unordered_map>
#include <assert.h>
#include <iomanip>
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
typedef double ld;

vector <int> g[maxn + 5];

int father[maxn + 5];

inline void rootify(int v) {
    for (auto i: g[v])
     if (i != father[v]) {
        father[i] = v;
        rootify(i);
    }
}

pair <ld, ld> value[maxn + 5];

inline ld query(int v) {
    return value[v].first + value[father[v]].second;
}

inline void spread_out(int v) {
    ld val = query(v) / g[v].size();
    value[v].second += val;
    value[father[v]].first += val;
    value[v].first = -value[father[v]].second;
}

inline void solve() {
    int n, c;
    cin >> n >> c;
    for (int i = 1; i < n; i++) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    value[c].first = 1;
    rootify(1);
    ld scr = 0;
    int m;
    cin >> m;
    while (m--) {
        int v;
        cin >> v;
        scr += query(v);
        spread_out(v);
    }
    cout << fixed << setprecision(6) << scr << "\n";
    for (int i = 1; i <= n; i++) {
        g[i].clear();
    }
    fill(value, value + n + 1, make_pair(0, 0));
}

signed main() {
    fastio();
    int t = 1;
    cin >> t;
    while (t--) solve();
}
