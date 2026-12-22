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
#define maxn 200'000
// #define int long long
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

vector <int> G[maxn + 5];

pii longest(int v, int f = -1) {
    // debug(green, v);
    pii mx = {-1, v};
    for (int i: G[v])
     if (i != f)
     mx = max(mx, longest(i, v));
    mx.first++;
    // debug(yellow, mx);
    return mx;
}

pii dp(int target, int v, int f = -1) {
    // debug(yellow, v, f);
    int paths = 0;
    vector <int> tails;
    for (int i: G[v]) 
     if (i != f) {
        auto [p, t] = dp(target, i, v);
        paths += p;
        tails.push_back(t);
    }
    if (tails.size() == 0) return (target == 1)? pii{1, 0} : pii{0, 1};
    sort(all(tails));
    debug(green, v, paths);
    debug(cyan, tails);
    auto can_join = [&](int k) {
        for (int i = 0; i < k; i++)
         if (tails[i] + tails[2 * k - i - 1] < target) return false;
        return true;
    };
    int l = 0, r = tails.size() / 2;
    while (l < r) {
        static int mid;
        mid = (l + r + 1) / 2;
        if (can_join(mid)) l = mid;
        else r = mid - 1;
    }
    paths += l;
    debug(violet, l);
    int tail;
    if (l * 2 == (int)tails.size()) {
        // return {paths, 1};
        tail = 1;
    } else {
        auto can_ommit = [&](int k, int x) {
            for (int i = 0; i < k; i++) {
                int i1 = i;
                int i2 = 2 * k - i;
                if (x <= i1) i1++;
                if (x >= i2) i2--;
                if (tails[i1] + tails[i2] < target) return false;
            }
            return true;
        };
        int l2 = 0, r2 = tails.size();
        while (l2 < r2) {
            static int mid;
            mid = (l2 + r2) / 2;
            if (can_ommit(l, mid)) r2 = mid;
            else l2 = mid + 1;
        }
        tail = tails[l2] + (v != 1);
        debug(blue, l2);
        if (tail == target) {
            tail = 0;
            paths++;
        }
    }
    debug(yellow, paths, tail);
    return {paths, tail};
}

inline void solve() {
    int n;
    cin >> n;
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    int diameter = longest(longest(1).second).first;
    int mx_order = bits(diameter) - 1;
    debug(orange, diameter, mx_order);
    cout << mx_order << " " << dp(1 << mx_order, 1).first << "\n";
    for (int i = 1; i <= n; i++) G[i].clear();
}

signed main() {
    // asrt(maxn + 0 != 0);
    // if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    cin >> t;
    while (t--) solve();
}
