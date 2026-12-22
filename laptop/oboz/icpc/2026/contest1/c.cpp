#include <iostream>
#include <iomanip>
#include <algorithm>
#include <cmath>
#include <vector>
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
#define red "\x1b[38;2;255;75;75m"
#define blue "\x1b[38;2;75;75;255m"
#define green "\x1b[38;2;75;255;75m"
#define gray "\x1b[38;2;140;140;140m"
#define cyan "\x1b[38;2;75;255;255m"
#define yellow "\x1b[38;2;255;255;75m"
#define violet "\x/1b[38;2;190;100;255m"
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
#define eps 1e-18
#define all(x) x.begin(),x.end()
#define rev(x) x.rbegin(),x.rend()
#define decrease(x) x,vector<x>,greater<x>
#define bits(x) ((x==0)?0:32-__builtin_clz(x))
#define arrsize(x) (sizeof(x)/sizeof(x[0]))
#define maxn
#define int long long
typedef long long ll;
typedef long double ld;
inline int popcount(int x) {
    static int scr;
    scr = 0;
    while (x > 0) {
        scr += x & 1;
        x >>= 1;
    }
    return scr;
}

constexpr ld pi = acosl(0) * 2;
ld expr(ld x, ld a) {
    constexpr ld b = sqrtl(3) / 2;
    return  0.5 + sin(x) / 2 - (a - cos(x) / 2) / tan(x) - b;
}

ld equation(ld a) {
    // ld x = pi / 3;
    // ld mnx, mn = inf;
    // ld inc = 1e-7;
    // while (x < pi / 2) {
    //     x += inc;
    //     ld e = expr(x, a);
    //     if (abs(e < mn)) {
    //         mnx = x;
    //         mn = e;
    //     }
    // }
    // return mnx;
    ld l = pi / 3, r = pi / 2;
    while (r - l > eps) {
        ld mid = (l + r) / 2;
        if (expr(mid, a) > 0) r = mid;
        else l = mid;
    }
    return l;
}

ld dist(ld a, ld b) {
    return sqrtl(a * a+ b * b);
}

inline void solve() {
    int n;
    cin >> n;
    string s;
    cin >> s;
    bool triangles = true;
    for (int i = 0; i < n; i++) triangles &= s[i] == 'T';
    if (triangles) {
        cout << setprecision(6) << fixed << n + n - 1 + 2 << "\n";
        return;
    }
    ld middle = n - 2;
    ld added = 0;
    if (s[0] == 'S') added += 3;
    else if (s[0] == 'C') added += pi / 2 + 1;
    else {
        int ind = 0;
        while (s[ind] == 'T') ind++;
        middle -= ind - 0.5;
        if (s[ind] == 'S') {
            added += ind + 1 + 1 + dist(ind - 0.5, 1 - sqrtl(3) / 2);
        } else {
            ld x = equation(ind);
            added += ind + 0.5 + (pi / 2 - x) / 2 + 1 + dist(0.5 + sin(x)/2 - sqrtl(3) / 2, ind - cos(x)/2);
        }
    }
    s = {rev(s)};
    if (s[0] == 'S') added += 3;
    else if (s[0] == 'C') added += pi / 2 + 1;
    else {
        int ind = 0;
        while (s[ind] == 'T') ind++;
        middle -= ind - 0.5;
        if (s[ind] == 'S') {
            added += ind + 1 + 1 + dist(ind - 0.5, 1 - sqrtl(3) / 2);
        } else {
            ld x = equation(ind);
            added += ind + 0.5 + (pi / 2 - x) / 2 + 1 + dist(0.5 + sin(x)/2 - sqrtl(3) / 2, ind - cos(x)/2);
        }
    }
    debug(green, added);
    cout << setprecision(6) << fixed << 2 * middle + added << "\n";
}

signed main() {
    // asrt(maxn + 0 != 0);
    // if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
