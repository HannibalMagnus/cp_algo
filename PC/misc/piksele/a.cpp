#include <bits/stdc++.h>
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
#define maxn 2'000
typedef long long ll;
typedef long double ld;
int popcount(int x) {
    int scr = 0;
    while (x > 0) {
        scr += x & 1;
        x >>= 1;
    }
    return scr;
}
#define tiiii tuple <int, int, int, int>

template <int base>
class Tree {
    int T[base << 1];
    int lz[base << 1];

    int lazy(int v) {
        T[v] += lz[v];
        if (v < base) {
            lz[2 * v] += lz[v];
            lz[2 * v + 1] = lz[v];
        }
        lz[v] = 0;
        return T[v];
    }

    int a, b, c;
    int upd(int v = 1, int l = 0, int r = base - 1) {
        lazy(v);
        if (r < a || b < l) return T[v];
        if (a <= l && r <= b) {
            lz[v] = c;
            return lazy(v);
        }
        int mid = (l + r) / 2;
        return T[v] = max(
            upd(v * 2, l, mid),
            upd(2 * v + 1, mid + 1, r)
        );
    }
    int que(int v = 1, int l = 0, int r = base - 1) {
        lazy(v);
        if (r < a || b < l) return -inf;
        if (a <= l && r <= b) return T[v];
        int mid = (l + r) / 2;
        return max(
            que(v * 2, l, mid),
            que(2 * v + 1, mid + 1, r)
        );
    }

    public:

    void update(int left, int right, int value) {
        a = left, b = right, c = value;
        upd();
    }
    int query(int left, int right) {
        a = left, b = right;
        return que();
    }
    void clear() {
        for (int i = 0; i < 2 * base; i++) T[i] = lz[i] = 0;
    }
};

Tree <1 << 11> T;

tiiii minx_x_y[maxa + 5];
int A;

int solve_for_box(int di, int dj) {
    vector <tiiii> events; // time | -1 open box / +1 close box | y1 | y2
    for (int i = 1; i <= A; i++) {
        auto [a, b, c, d] = minx_x_y[i];
        if (a == 0) continue;
        int x1 = max(b - di + 1, 1), x2 = a, y1 = max(d - dj + 1, 1), y2 = c;
        if (x1 > x2 || y1 > y2) continue;
        debug(yellow, i, x1, x2, y1, y2);
        events.push_back({x1, -1, y1, y2});
        events.push_back({x2, +1, y1, y2});
    }
    sort(all(events));
    debug(cyan, events);
    int mx = 0;
    T.clear();
    for (auto [time, type, y1, y2]: events) {
        T.update(y1, y2, -type);
        mx = max(mx, T.query(1, maxn));
    }
    debug(green, mx, di, dj);
    return mx;
}

void solve() {
    int n, m, s, colors = 0;
    cin >> n >> m >> s;
    for (int i = 1; i <= n; i++)
     for (int j = 1; j <= m; j++) {
        int x;
        cin >> x;
        A = max(x, A);
        auto [a, b, c, d] = minx_x_y[x];
        if (a == 0) {
            minx_x_y[x] = {i, i, j, j};
            colors++;
        } else minx_x_y[x] = {min(a, i), max(b, i), min(c, j), max(d, j)};
    }
    #ifdef DEBUG
    for (int i = 1; i <= A; i++) debug(blue, minx_x_y[i]);
    #endif
    int mx = 0;
    for (int i = 1; i <= min(n, s); i++) mx = max(mx, solve_for_box(i, min(s / i, m)));
    cout << colors - mx << "\n";
}

signed main() {
    asrt(maxn + 0 != 0);
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
