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
#define maxn 500'000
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

vector <int> g[maxn + 5];
int parent[maxn + 5];
int depth[maxn + 5];
inline void root(int v = 1, int f = 1, int d = 1) {
    parent[v] = f;
    depth[v] = d;
    for (int i: g[v])
     if (i != f)
     root(i, v, d + 1);
}

int pre_arr[maxn + 5];
vector <int> children_values[maxn + 5];
inline void solve_for_k(int n, int k) {
    static int scr;
    scr = 0;
    static vector <pii> order;
    order.clear();
    for (int i = k; i <= n; i += k) order.push_back({-depth[i], i});
    sort(all(order));
    for (auto [dummy, i]: order) {
        static int dp;
        dp = 1;
        for (int j: children_values[i]) dp = (dp * j) % mod;
        children_values[i].clear();
        scr += dp;
        if (parent[i] % k == 0) children_values[parent[i]].push_back(dp + 1);
    }
    pre_arr[k] = scr % mod;
}

vector <int> divisors[maxn + 5];
inline void get_divisors(int n) {
    for (int i = 1; i <= n; i++)
     for (int j = 2 * i; j <= n; j += i)
     divisors[j].push_back(i);
}

inline void fix(int n) {
    get_divisors(n);
    for (int i = n; i > 1; i--) {
        debug(green, pre_arr[i], i, divisors[i]);
        for (auto j: divisors[i])
         pre_arr[j] = (pre_arr[j] - pre_arr[i] + mod) % mod;
    }
}

inline void solve() {
    int n;
    cin >> n;
    for (int i = 1; i < n; i++) {
        static int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    root();
    for (int k = 1; k <= n; k++) solve_for_k(n, k);
    fix(n);
    for (int i = 1; i <= n; i++) cout << pre_arr[i] << " ";
    cout << "\n";
}

signed main() {
    asrt(maxn + 0 != 0);
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
