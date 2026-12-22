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
#define maxn 200'000
typedef long long ll;
typedef long double ld;

unordered_map <int, int> comrades[maxn + 5]; // third vertex in triangle with edge [i][j]
unordered_map <int, int> comrades2[maxn + 5]; // in case there's a second triangle with edge [i][j]

vector <tuple <int, int, int> > edges;

void add_comrades(int a, int b, int c) {
    auto add = [&](int x, int y, int z) {
        if (comrades[x].find(y) == comrades[x].end()) comrades[x][y] = z;
        else if (comrades[x][y] != z) comrades2[x][y] = z;
    };
    // all permutations of (a,b,c)
    add(a, b, c);
    add(b, a, c);
    add(a, c, b);
    add(c, a, b);
    add(b, c, a);
    add(c, b, a);
}

// all cycle <without[a,b] / with[a,b]>, not on the site of bad
tuple <ll, ll, ll> dp(int a, int b, int bad = -1) {
    int c = comrades[a][b];
    if (c == bad) c = comrades2[a][b];
    if (c == 0) return {0, 0, 1};
    auto l = dp(a, c, b);
    auto [l1, l2, l3] = l;
    auto r = dp(b, c, a);
    auto [r1, r2, r3] = r;
    tuple <ll, ll, ll> res = {
        (l1 + r1 + l2 + r2) % mod7,
        (l3 * r3) % mod7,
        (l3 * r3 + 1) % mod7
    };
    debug(a, b, bad);
    debug(l, r, res);
    return res;
}

int arr_l[maxn + 5];
// int arr_r[maxn + 5];

void solve() {
    int n;
    cin >> n;
    for (int i = 1; i <= n - 3; i++) {
        int a, b;
        cin >> a >> b;
        if (a > b) swap(a, b);
        edges.push_back({b - a, a, b});
    }
    edges.push_back({n - 1, 1, n});
    for (int i = 1; i < n; i++) {
        arr_l[i] = i + 1;
        // arr_r[i + 1] = i;
    }
    sort(all(edges));
    for (auto [d, a, b]: edges) {
        add_comrades(a, b, arr_l[a]);
        arr_l[a] = b;
    }
    auto [dp1, dp2, dp3] = dp(1, 2);
    cout << dp1 + dp2 << "\n";
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
