#include <iostream>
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

// const int base = 1 << 20;
// class Tree {
//     int T[base << 1];
//     public:
//     void update(int l, int r, int val) {
//         l += base;
//         r += base;
//         while (l <= r) {
//             if (l & 1) T[l] = val;
//             if (!(r & 1)) T[r] = val;
//             l = (l + 1) >> 1;
//             r = (r - 1) >> 1;
//         }
//     }
//     int query(int x) {
//         x += base;
//         int mx = 0;
//         while (x) {
//             mx = max(mx, T[x]);
//             x >>= 1;
//         }
//         return mx;
//     }
// }

// Tree tl, tr;

int p[maxn + 5];

vector <tuple <int, int, int>> sl, sr;
int ans[maxn + 5];

void is_shadowed(vector <tuple <int, int, int> > v) {
    int shadows = 0;
    for (auto [pos, t, ind]: v) {
        if (t == 0) {
            debug(cyan, ind, shadows);
            if (shadows > 0) ans[ind]++;
        } else {
            shadows -= t;
        }
    }
}

inline void solve() {
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> p[i];
    for (int i = 1; i <= n; i++) {
        static int h;
        cin >> h;
        sl.push_back({p[i] - h, -1, 0});
        sl.push_back({p[i], 1, 0});
        sr.push_back({p[i] + h, 1, 0});
        sr.push_back({p[i], -1, 0});
    }
    for (int i = 1; i <= m; i++) {
        static int a;
        cin >> a;
        sl.push_back({a, 0, i});
        sr.push_back({a, 0, i});
    }
    sort(all(sl));
    sort(all(sr));
    debug(green, sl);
    debug(yellow, sr);
    is_shadowed(sl);
    is_shadowed(sr);
    for (int i = 1; i <= m; i++) cout << ans[i] << " ";
    cout << "\n";
}

signed main() {
    // asrt(maxn + 0 != 0);
    // if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
