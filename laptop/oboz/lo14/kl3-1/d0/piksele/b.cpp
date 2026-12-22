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
template<class A, class B, class C, class D>
ostream& operator<<(ostream& o, const tuple<A, B, C, D>& t) {
    return o << '(' << get<0>(t) << ", " << get<1>(t) << ", " << get<2>(t) << ", " << get<3>(t) << ')';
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
#define maxa 2'000
typedef long long ll;
typedef long double ld;

tuple <int, int, int, int> minx_x_y[maxa + 5];

bool in(tuple <int, int, int, int> bound, int i) {
    auto [a, b, c, d] = bound;
    auto [a2, b2, c2, d2] = minx_x_y[i];
    return a <= a2 && b2 <= b && c <= c2 && d2 <= d;
}

void solve() {
    int w, h, s, mx_a = 0, colors = 0;
    cin >> w >> h >> s;
    for (int i = 1; i <= w; i++)
     for (int j = 1; j <= h; j++) {
        int x;
        cin >> x;
        mx_a = max(x, mx_a);
        auto [a, b, c, d] = minx_x_y[x];
        if (a == 0) {
            minx_x_y[x] = {i, i, j, j};
            colors++;
        } else minx_x_y[x] = {min(a, i), max(b, i), min(c, j), max(d, j)};
    }
    int mx = 0;
    for (int i = 1; i <= mx_a; i++)
     for (int j = i; j <= mx_a; j++) {
        auto [a1, b1, c1, d1] = minx_x_y[i];
        auto [a2, b2, c2, d2] = minx_x_y[j];
        if (a1 == 0 || a2 == 0) continue;
        tuple <int, int, int, int> bound = {min(a1, a2), max(b1, b2), min(c1, c2), max(d1, d2)};
        debug(i, j);
        debug(minx_x_y[i], minx_x_y[j]);
        debug(bound);
        auto [a, b, c, d] = bound;
        if ((b - a + 1) * (d - c + 1) <= s) {
            int cnt = 0;
            for (int k = 1; k <= mx_a; k++) cnt += in(bound, k);
            mx = max(mx, cnt);
            debug(cnt);
        }
        #ifdef DEBUG
        cerr << "\n";
        #endif
    }
    cout << colors - mx << '\n';
}

signed main() {
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
