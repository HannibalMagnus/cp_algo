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
#define violet "\x1b[38;2;155;30;255m"
#define reset "\x1b[0m"
#define bold "\x1b[1m"
#define underline "\x1b[4m"
#define italic "\x1b[3m"
#define strikethrough "\x1b[9m"
#define invert "\x1b[7m"
//#define DEBUG
#ifdef DEBUG
#define fastio()
#define debug(x...) cerr << "[" #x "]: ", [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << reset << "\n"
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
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
#define maxn 20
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

int n;

vector <pii> edges;

int dp[(1 << maxn) + 5]; // 0 - instant defeat | 1 - losing strategy | 2 - drawing strategy | 3 - winning strategy
int length[(1 << maxn) + 5];
bool dp_set[(1 << maxn) + 5];

int get_dp(int mask) {
    if (dp_set[mask]) return dp[mask];
    dp_set[mask] = true;
    int i = popcount(mask);
    if (i == n - 1) return dp[mask] = 2;
    debug(violet, i);
    auto [a, b] = edges[i];
    bool bit_a = (mask >> a) & 1;
    bool bit_b = (mask >> b) & 1;
    if (bit_a && bit_b) return dp[mask] = 0;
    int dp_a = 3;
    int dp_b = 3;
    int length_a = 0;
    int length_b = 0;
    if (!bit_a) {
        dp_a = get_dp(mask | (1 << a));
        length_a = length[mask | (1 << a)] + 1;
    }
    if (!bit_b) {
        dp_b = get_dp(mask | (1 << b));
        length_b = length[mask | (1 << b)] + 1;
    }
    if (dp_a <= 1 || dp_b <= 1) {
        length[mask] = inf;
        if (dp_a <= 1) length[mask] = min(length[mask], length_a);
        if (dp_b <= 1) length[mask] = min(length[mask], length_b);
        return dp[mask] = 3;
    }
    if (dp_a == 2 || dp_b == 2)
     return dp[mask] = 2;
    length[mask] = max(length_a, length_b);
    return dp[mask] = 1;
}

void solve() {
    cin >> n;
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        edges.push_back({u - 1, v - 1});
    }
    if (get_dp(0) == 2) cout << "-1\n";
    else cout << length[0] + 1 << "\n";
}

signed main() {
    if (maxn + 0 == 0) {
        cerr << "WARNING - maxn is undefined\n";
        cin.get();
    }
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
