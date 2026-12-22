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
#define maxn 100'000
typedef long long ll;
typedef long double ld;

vector <pii> cities;

tuple <int, bool, int> solve_for_y(int mid_y) { // score smallest_on_top x
    int on_top = 0;
    for (auto [x, y]: cities)
     if (y >= mid_y)
     on_top++;
    int on_bottom = cities.size() - on_top;
    debug(mid_y, on_top, on_bottom);
    int mx_low = -1;
    int left_top = 0;
    int left_bottom = 0;
    bool small_on_top;
    int mid_x;
    for (int i = 0; i < (int)cities.size(); i++) {
        auto [x, y] = cities[i];
        if (y >= mid_y) left_top++;
        else left_bottom++;
        if (i < (int)cities.size() - 1)
         if (cities[i].first == cities[i + 1].first)
         continue;
        bool side;
        int top_mn = min(left_top, on_top - left_top);
        int bottom_mn = min(left_bottom, on_bottom - left_bottom);
        side = (top_mn < bottom_mn);
        int mn = min(top_mn, bottom_mn);
        if (mn > mx_low) {
            mx_low = mn;
            small_on_top = side;
            mid_x = x + 1;
        }
        debug(x, y, left_top, left_bottom);
    }
    #ifdef DEBUG
    cerr << "\n";
    #endif
    return {mx_low, (bool)small_on_top, mid_x};
}

int bin_search(int min_y, int max_y) {
    int l = min_y, r = max_y;
    while (l < r) {
        if (r - l == 1) {
            if (get<0>(solve_for_y(l)) > get<0>(solve_for_y(r))) return l;
            return r;
        }
        int mid = (l + r) / 2;
        if (get<1>(solve_for_y(mid))) r = mid;
        else l = mid;
    }
    return l;
}

void solve() {
    int n;
    cin >> n;
    cities.clear();
    int min_y = inf, max_y = -inf;
    for (int i = 0; i < n; i++) {
        int x, y;
        cin >> x >> y;
        min_y = min(min_y, y);
        max_y = max(max_y, y);
        cities.push_back({x, y});
    }
    sort(all(cities));
    int y = bin_search(min_y, max_y);
    auto [val, dummy, x] = solve_for_y(y);
    cout << val << "\n" << x << " " << y << "\n";
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    cin >> t;
    while (t--) solve();
}
