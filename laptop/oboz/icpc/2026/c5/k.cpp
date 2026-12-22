#include <bits/stdc++.h>
// #include <iostream>
// #include <cmath>
// #include <queue>
// #include <unordered_map>
// #include <iomanip>
// #include <algorithm>
// #include <vector>
// #include <bits/floatn.h>
// #include <assert.h>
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
#define red "\x1b[38;2;255;75;75m"
#define blue "\x1b[38;2;75;75;255m"
#define green "\x1b[38;2;75;255;75m"
#define gray "\x1b[38;2;140;140;140m"
#define cyan "\x1b[38;2;75;255;255m"
#define yellow "\x1b[38;2;255;255;75m"
#define violet "\x1b[38;2;190;100;255m"
#define orange "\x1b[38;2;255;180;50m"
#define reset "\x1b[0m"
#define bold "\x1b[1m"
#define underline "\x1b[4m"
#define italic "\x1b[3m"
#define strikethrough "\x1b[9m"
#define invert "\x1b[7m"
//#define DEBUG
#ifdef DEBUG
#define fastio()
#define deb(x...) cerr << "[" #x "]: ", [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << reset << "\n"
#define debug(c, x...) cerr << "[" #x "]: " << c, [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << reset << "\n"
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define deb(...)
#define debug(...)
#endif
#ifdef LOCAL
#define asrt(x) if (!(x)) { cerr << red << bold << "Assertion failed: " << reset << italic << #x << reset << " in line " << __LINE__ << endl; exit(1); }
#else
#define asrt(x)
#endif
#define pii pair<int,int>
#define inf 1'000'000'000
#define llinf 2'000'000'000'000'000'000
#define ntmod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define eps 0.00000000001
#define all(x) x.begin(),x.end()
#define rev(x) x.rbegin(),x.rend()
#define decrease(x) x,vector<x>,greater<x>
#define bits(x) ((x==0)?0:32-__builtin_clz(x))
#define arrsize(x) (sizeof(x)/sizeof(x[0]))
#define maxn
#define int long long
typedef long long ll;
typedef _Float128 ld;
inline int popcount(int x) {
    static int scr;
    scr = 0;
    while (x > 0) {
        scr += x & 1;
        x >>= 1;
    }
    return scr;
}

pair <ld, ld> intersetcions(pii center, int rad, pii p1, pii p2) {
    auto [cx, cy] = center;
    auto [x1, y11] = p1;
    auto [x2, y2] = p2;
    int dx = x2 - x1, dy = y2 - y11;
    debug(red, dx, dy);

    // (cx-(x1+t*dx))^2+(cy-(y1+t*dy))=r^2
    ld a = dx * dx + dy * dy;
    ld b = (ld)2 * (dx * (x1 - cx) + dy * (y11 - cy));
    ld c = (ld)cx * cx - 2 * cx * x1 + cy * cy + x1 * x1 - 2 * cy * y11 + y11 * y11 - rad * rad;
    debug(blue, a, b, c);
    ld delta = b * b - 4 * c * a;
    debug(cyan, delta);
    if (delta < 0) return {-1, -1};
    delta = sqrtl((long double)delta);
    ld t1 = (-b-delta) / (2 * a);
    ld t2 = (-b+delta) / (2 * a);
    debug(violet, t1, t2);
    if (t1 > t2) swap(t1, t2);
    if (t2 < 0 or t1 > 1) return {-1, -1};
    t1 = max(t1, (ld)0);
    t1 = min(t1, (ld)1);
    t2 = max(t2, (ld)0);
    t2 = min(t2, (ld)1);
    return {t1, t2};
}

ld dist(ld a, ld b, ld c, ld d) {
    ld dx = c - a;
    ld dy = d - b;
    return sqrtl((long double)(dx * dx + dy * dy));
}

inline void solve() {
    int cx1, cy1, r1;
    cin >> cx1 >> cy1 >> r1;
    int cx2, cy2, r2;
    cin >> cx2 >> cy2 >> r2;
    int a, b, c, d;
    cin >> a >> b >> c >> d;
    auto [ta1, ta2] = intersetcions({cx1, cy1}, r1, {a, b}, {c, d});
    auto [tb1, tb2] = intersetcions({cx2, cy2}, r2, {a, b}, {c, d});
    if (tb2 < tb1) {
        swap(ta1, tb1);
        swap(tb1, tb2);
    }
    ld t;
    if (ta1 > -0.5 && tb1 > -0.5) {
        debug(orange, tb1<ta2);
        if (tb1 < ta2) t = max(tb2, ta2) - min(ta1, tb1);
        else t = ta2 - ta1 + tb2 - tb1;
    } else if (ta1 < -0.5 and tb1 < -0.5) t = 0;
    else {
        t = ta2 - ta1 + tb2 - tb1;
    }
    debug(green, ta1, ta2, tb1, tb2, t);
    cout << setprecision(8) << fixed << (long double)(t * dist(a, b, c, d)) << "\n";
}

signed main() {
    // asrt(maxn + 0 != 0);
    // if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
