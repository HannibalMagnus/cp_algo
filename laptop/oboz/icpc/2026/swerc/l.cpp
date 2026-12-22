#include <iostream>
#include <queue>
#include <unordered_map>
#include <iomanip>
#include <algorithm>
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
#define maxn 100'000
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

struct hat {
    int rad_l;
    int rad_r;
    int height;
    hat* l;
    hat* r;
    // bool operator<(const hat &x) {return h < x.h;}
    hat(int set_rad = 0, int set_height = 0) {
        rad_l = set_rad;
        rad_r = set_rad;
        height = set_height;
        l = nullptr;
        r = nullptr;
    }
};

auto operator<<(ostream& o, const hat *x) -> decltype(o) {
    o << "(" << x->rad_l << ", " << x->height << ", " << x->rad_r << ")";
    return o;
}

vector <pair <int, hat*> > v;
int heights[maxn + 5];
int rads[maxn + 5];

void merge(hat *x) {
    debug(yellow, x);
    hat *l = x->l;
    hat *r = x->r;
    debug(green, l, r);
    if (l->height <= r->height) {
        l->rad_r = max(l->rad_r, x->rad_l + x->rad_r);
    } else {
        r->rad_l = max(r->rad_l, x->rad_l + x->rad_r);
    }
    r->l = l;
    l->r = r;
    delete x;
}

inline void solve() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> heights[i];
    hat* prev = new hat(0, inf + 1);
    v.clear();
    v.push_back({inf + 1, prev});
    auto add_hat = [&](int height, int rad) {
        hat *x = new hat(rad, height);
        prev->r = x;
        x->l = prev;
        v.push_back({height, x});
        prev = x;
    };
    for (int i = 1; i <= n; i++) {
        cin >> rads[i];
        add_hat(heights[i], rads[i]);
    }
    add_hat(inf + 1, 0);
    sort(all(v));
    debug(cyan, v);
    for (int i = 0; i < n - 1; i++) merge(v[i].second);
    hat* last = v[n - 1].second;
    cout << last->rad_l + last->rad_r << "\n";
    delete v[n - 1].second;
    delete v[n].second;
    delete v[n + 1].second;
}

signed main() {
    // asrt(maxn + 0 != 0);
    // if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    cin >> t;
    while (t--) solve();
}
