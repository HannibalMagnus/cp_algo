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
#define maxn
#define int long long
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

vector <pii> original;
vector <tuple <int, int, int>> points;

int dist(int i, int j) {
    auto [x1, y1] = original[i - 1];
    auto [x2, y2] = original[j - 1];
    int dx = abs(x2) - abs(x1), dy = abs(y2) - abs(y1);
    return dx * dx + dy * dy;
}

set <pii> active;

int rotate(pii p) {
    auto [x, y] = p;
    if (x >= 0 && y >= 0) return 1;
    if (x < 0 && y >= 0) return 2;
    if (x >= 0 && y < 0) return 3;
    return 4;
}

void solve() {
    int n;
    cin >> n;
    debug(green, n);
    for (int i = 1; i <= n; i++) {
        static int x, y;
        cin >> x >> y;
        debug(yellow, x, y);
        original.push_back({x, y});
        points.push_back({abs(x), abs(y), i});
    }
    sort(all(points));
    int best = inf;
    int bi, bj;
    int ind = 0;
    for (auto [x, y, i]: points) {
        debug(blue, x, y, i);
        debug(violet, active);
        // while (get<0>(points[ind]) + best < x) {
        //     auto [x2, y2, j] = points[ind];
        //     active.erase({y2, j});
        // }

        int diff = sqrtl(best) + 1;
        int mn_y = y - diff, mx_y = y + diff;
        auto it = active.lower_bound({mn_y, 0});
        while (it != active.end()) {
            if (it->first > mx_y) break;
            int j = it->second;
            debug(orange, *it);
            int d = dist(i, j);
            debug(cyan, d, best);
            if (d < best) {
                best = d;
                bi = i;
                bj = j;
                debug(cyan, best);
            }
            it++;
        }   

        active.insert({y, i});
    }

    cout << bi << " " << rotate(original[bi - 1]) << " " << bj << " " << rotate({-original[bj - 1].first, -original[bj - 1].second}) << "\n";
}

signed main() {
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
    // asrt(maxn + 0 != 0);
    // if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
