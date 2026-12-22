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
#define maxn 1'000'000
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

int where[maxn + 5];

vector <pii> res;

void solve() {
    int n, m;
    cin >> n >> m;
    int empty = 0;
    int one = 0;
    pii mn = {inf, inf}, mx = {0, 0};
    for (int i = 1; i <= m; i++) {
        static int k, k2;
        cin >> k;
        k2 = k;
        if (k == 0) empty = i;
        debug(yellow, k);
        while (k--) {
            int a;
            cin >> a;
            where[a] = i;
            debug(orange, a, i);
            if (one == i)
             if (where[a - 1] != i)
             one = 0;
            if (a == 1) one = i;
            if (k == 0) mn = min(mn, {a, i});
            if (k2 == k + 1) mx = max(mx, {a, i});
        }
    }
    if (mn.first < mx.first) {
        for (int i = 1; i <= n; i++) {
            if (where[i] == mx.second) {
                res.push_back({where[i], mn.second});
                where[i] = mn.second;
            }
            debug(yellow, i, where[i]);
        }
        empty = mx.second;
    }
    debug(green, empty, one);
    if (empty) {
        for (int i = 1; i <= n; i++) res.push_back({where[i], empty});
    } else if (one) {
        for (int i = 1; i <= n; i++) {
            debug(cyan, i, where[i]);
            if (where[i] != one)
             res.push_back({where[i], one});
        }
    } else {
        cout << "-1\n";
        return;
    }
    cout << res.size() << "\n";
    for (auto [a, b]: res) cout << a << " " << b << "\n";
}

signed main() {
    asrt(maxn + 0 != 0);
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
