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
#define maxn
typedef long long ll;
typedef long double ld;

ld r;
vector< tuple <ld, ld, ld, ld> > thougts;

ll get_scr (ld t) {
    ll scr = 0;
    for (auto [x, y, vx, vy]: thougts) {
        x += vx * t;
        y += vy * t;
        scr += (r * r + eps > x * x + y * y);
    }
    return scr;
}

void solve() {
    int n;
    cin >> n >> r;
    ld xk, yk, vxk, vyk;
    cin >> xk >> yk >> vxk >> vyk;
    for (int i = 1; i <= n; i++) {
        ld x, y, vx, vy;
        cin >> x >> y >> vx >> vy;
        x -= xk; y -= yk; vx -= vxk; vy -= vyk;
        thougts.push_back({x, y, vx, vy});
    }
    ll mx = 0;
    for (ld t = 0; t < 100; t += 0.001)
     mx = max(mx, get_scr(t));
    cout << mx << "\n";
}

signed main() {
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
