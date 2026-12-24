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

template <int base>
class Trie {
    public: 
    int root = 1;
    int nxt = 1;
    int father[base + 5];
    int depth[base + 5];
    vector <int> children[base + 5];
    bool end[base + 5];
    inline int go(int v, char c) {
        if (children[v][c - 'a'] == 0) {
            children[v][c - 'a'] = ++nxt;
            children[nxt].resize(26, 0);
            father[nxt] = v;
            depth[nxt] = depth[v] + 1;
            debug(red, c, nxt, v);
        }
        return children[v][c - 'a'];
    }
    inline void add(string s) {
        int v = root;
        for (char c: s) v = go(v, c);
        end[v] = true;
    }
    Trie() {
        children[root].resize(26, 0);
    }
};

Trie <maxn + 5> T;

tuple <int, int, int, int> dp[maxn + 5]; // start / end 00 01 10 11

inline void set_dp(int v) {
    int d = T.depth[v];
    int tmp00 = 0, tmp01 = d, tmp10 = inf, tmp11 = 0;
    if (T.end[v]) {
        tmp00 = d + 1;
        tmp01 = d + 2;
        tmp10 = 1;
        tmp11 = 2;
    }
    for (int i: T.children[v])
     if (i != 0) {
        set_dp(i);
        auto [d00, d01, d10, d11] = dp[i];
        tmp00 = min({tmp00 + d00, tmp01 + d10 + 1, tmp10 + d01 + 1});
        tmp01 = min({tmp00 + d01 + 1, tmp01 + d11 + 2, tmp01 + d00, tmp11 + d01 + 1});
        tmp10 = min({tmp00 + 1 + d10, tmp10 + d00, tmp11 + d10 + 1, tmp10 + d11 + 2});
        tmp11 = min({tmp10 + d01 + 1, tmp01 + d10 + 1, tmp11 + d11 + 2});
    }
    debug(cyan, v, T.depth[v]);
    debug(yellow, tmp00, tmp01, tmp10, tmp11);
    dp[v] = {tmp00, tmp01, tmp10, tmp11};
}

void solve() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        string s;
        cin >> s;
        T.add(s);
    }
    set_dp(T.root);
    cout << get<0>(dp[T.root]) << "\n";
}

signed main() {
    asrt(maxn + 0 != 0);
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}