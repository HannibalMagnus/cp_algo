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

template <int base>
class Tree {
    int T[base << 1];
    int lz[base << 1];
    void lazy(int v) {
        T[v] += lz[v];
        if (v < base) {
            lz[2 * v] += lz[v];
            lz[2 * v + 1] = lz[v];
        }
        lz[v] = 0;
    }
    int a, b, c;
    int upd(int v = 1, int l = 0, int r = base - 1) {
        lazy(v);
        debug(v, l, r, T[v]);
        if (r < a || l > b) return T[v];
        if (a <= l && r <= b) {
            lz[v] = c;
            lazy(v);
            debug(T[v]);
            return T[v];
        }
        int mid = (l + r) / 2;
        T[v] = max(upd(2 * v, l, mid), upd(2 * v + 1, mid + 1, r));
        debug(v, T[v]);
        return T[v];
    }
    public:
    void clear() {
        for (int i = 0; i < (base << 1); i++)
         T[i] = lz[i] = 0;
    }
    void update(int l, int r, int val) {
        a = l, b = r, c = val;
        upd();
    }
    int query() {
        lazy(1);
        return T[1];
    }
};

Tree <1 << 2> T;

int broom(vector <tuple <int, int, int, int> > v) {
    T.clear();
    int mx = 0;
    vector <tuple <int, int, int, int> > events;
    for (auto [a, b, c, d]: v) {
        events.push_back({a, -1, c, d});
        events.push_back({b, 1, c, d});
    }
    sort(all(events));
    debug(events);
    for (auto [a, b, c, d]: events) {
        T.update(c, d, -b);
        debug(a, -b, c, d, T.query());
        mx = max(mx, T.query());
    }
    return mx;
}

tuple <int, int, int, int> minx_x_y[maxa + 5];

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
    debug(mx_a);
    auto solve_for_h = [&](int height) {
        int width = s / height;
        vector <tuple <int, int, int, int> > left_corners;
        for (int i = 1; i <= mx_a; i++)
         if (get<0>(minx_x_y[i]) > 0) {
            auto [a, b, c, d] = minx_x_y[i];
            debug(a, b, c, d);
            if (b - height + 1 <= a && d - width + 1 <= c)
             left_corners.push_back({b - height + 1, a, d - width + 1, c});
        }
        return broom(left_corners);
    };
    int mx = 0;
    for (int i = 1; i <= w; i++)
     mx = max(mx, solve_for_h(i));
    cout << colors - mx << "\n";
}

signed main() {
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
