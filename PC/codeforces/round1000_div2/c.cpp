#include <bits/stdc++.h>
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
#define maxn 200'000
typedef long long ll;
typedef long double ld;

vector <int> g[maxn + 5];
bool neighbours(int u, int v) {
    for (int i: g[u])
     if (i == v)
     return true;
    return false;
}

void solve() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) g[i].clear();
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    if (n == 2) {
        cout << "0\n";
        return;
    }
    int mx1 = 0, mx2 = 0, mx3 = 0;
    int ind1, ind2, ind3;
    for (int i = 1; i <= n; i++) {
        int x = g[i].size();
        if (x > mx1) {
            mx3 = mx2;
            ind3 = ind2;
            mx2 = mx1;
            ind2 = ind1;
            mx1 = x;
            ind1 = i;
        } else if (x > mx2) {
            mx3 = mx2;
            ind3 = ind2;
            mx2 = x;
            ind2 = i;
        } else if (x > mx3) {
            mx3 = x;
            ind3 = i;
        }
    }
    debug(mx1, mx2, mx3);
    debug(ind1, ind2, ind3);
    int x1 = mx1 + mx2 - 1, x2 = mx2 + mx3 - 1, x3 = mx3 + mx1 - 1;
    if (neighbours(ind1, ind2)) x1 -= 1;
    if (neighbours(ind3, ind2)) x2 -= 1;
    if (neighbours(ind1, ind3)) x3 -= 1;
    cout << max({x1, x2, x3}) << "\n";
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    cin >> t;
    while (t--) solve();
}
