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
#define maxn 100'000
typedef long long ll;
typedef long double ld;

unordered_map <int, int> dist[maxn + 5];

int slow_update(int i, int j, int x, int n) {
    int scr = 0;
    for (int k = 1; k <= n; k++)
     if (k != i && k != j) {
        if (dist[i][k] + dist[k][j] != dist[i][j]) scr--;
        if (dist[i][k] + dist[k][j] != x) scr++;
    }
    dist[i][j] = x;
    dist[j][i] = -x;
    return scr;
}

int fast_update(int i, int j, int x, int center) {
    int scr = 0;
    if (dist[i][j] + dist[j][center] + dist[center][i] != 0) scr--;
    dist[i][j] = x;
    dist[j][i] = -x;
    if (dist[i][j] + dist[j][center] + dist[center][i] != 0) scr++;
    return scr;
}

void solve() {
    int n, q;
    cin >> n >> q;
    int good_cycles = 0;
    ll center = 123'456'789'023'456'783 % n + 1;
    while (q--) {
        int a, b, c;
        cin >> a >> b >> c;
        if (a == center || b == center)
         good_cycles += slow_update(a, b, c, n);
        else
         good_cycles += fast_update(a, b, c, center);
        cout << ((good_cycles > 0)? "YES\n" : "NO\n");
    }
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
