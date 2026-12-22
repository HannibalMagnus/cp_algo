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
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
#endif
#ifdef LOCAL
#define asrt(x) if (!(x)) { cerr << "Assertion failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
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
#define maxn 20
typedef long long ll;
typedef long double ld;

namespace Adelbracht {
    void solve (int n) {
        int dummy;
        while (--n) cin >> dummy >> dummy;
        int q;
        cin >> q;
        while (q--) {
            static string s;
            cin >> s;
            cout << s << endl;
        }
    }
}

namespace Kunegunde {
    int n;
    vector <pii> g[maxn + 5];

    pii parent[maxn + 5];
    void root(int v, int f = -1, int ind = -1) {
        parent[v] = {f, ind};
        for (auto [i, j]: g[v])
         if (i != f)
         root(i, v, j);
    }

    void query() {
        int d, l;
        cin >> l >> d;
        while (d--) {
            int v;
            cin >> v;
            int scr = 0;
            while (v != 0) {
                cout << "? " << parent[v].second << endl;
                int temp;
                cin >> temp;
                scr += temp;
                v = parent[v].first;
            }
            cout << "! " << scr << endl;
        }
    }

    void solve(int set_n) {
        n = set_n;
        for (int i = 0; i < n - 1; i++) {
            int a, b;
            cin >> a >> b;
            g[a].push_back({b, i});
            g[b].push_back({a, i});
        }
        root(0);
        int q;
        cin >> q;
        while (q--) query();
    }
}

void solve() {
    int t, n;
    char c;
    cin >> t >> c >> n;
    if (c == 'A') Adelbracht::solve(n);
    else Kunegunde::solve(n);
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
