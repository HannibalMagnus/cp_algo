#include <iostream>
#include <algorithm>
#include <vector>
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
#define maxn
#define int long long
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

ll fpow(ll a, ll b, ll m) {
    if (b == 0) return 1;
    if (b & 1) return (a * fpow(a, b - 1, m)) % m;
    return fpow((a * a) % m, b / 2, m);
}

string arr[200];
string arr2[200];

unordered_map <ll, unordered_map <ll, int> > mp;

int n, m, n2, m2;

pair <ll, ll> make_hash(int si, int sj, int di, int dj) {
    debug(cyan, si, sj, di, dj);
    ll h1 = 0, h2 = 0;
    for (int i = 0; i < n2; i++)
     for (int j = 0; j < m2; j++)
     if (arr[si + i * di][sj + j * dj] == '+') {
        h1 = (h1 + fpow(7, i * m2 + j, mod7)) % mod7;
        h2 = (h2 + fpow(7, i * m2 + j, mod9)) % mod9;
        if (si == 6 && sj == 1) {
            debug(red, i, j, arr[si + i * di][ sj + j * dj]);
            debug(yellow, h1, h2);
        }
    }
    return {h1, h2};
}
pair <ll, ll> make_hash2(int si, int sj, int di, int dj) {
    debug(green, si, sj, di, dj);
    ll h1 = 0, h2 = 0;
    for (int i = 0; i < m2; i++)
     for (int j = 0; j < n2; j++)
     if (arr2[si + i * di][sj + j * dj] == '+') {
        h1 = (h1 + fpow(7, i * n2 + j, mod7)) % mod7;
        h2 = (h2 + fpow(7, i * n2 + j, mod9)) % mod9;
        if (si == 6 && sj == 6) {
            debug(red, i, j, arr[si + i * di][ sj + j * dj]);
            debug(yellow, h1, h2);
        }
    }
    return {h1, h2};
}

int unique(int si, int sj) {
    pair <ll, ll> a, b, c, d, mx;
    a = make_hash(si, sj, 1, 1);
    b = make_hash(si + n2 - 1, sj + m2 - 1, -1, -1);
    mx = max(a, b);
    if (n2 == m2) {
        int j2 = n - si - n2, i2 = sj;
        debug(blue, si, sj, i2, j2);
        c = make_hash2(i2, j2, 1, 1);
        d = make_hash2(i2 + m2 - 1, j2 + n2 - 1, -1, -1);
        mx = max({a, b, c, d});
    }
    auto [mx1, mx2] = mx;
    debug(orange, a, b, c, d);
    debug(violet, si, sj, mx);
    if (mp[mx1][mx2] > 0) return 0;
    mp[mx1][mx2] = 1;
    return 1;
}

inline void solve() {
    cin >> n >> m;
    for (int i = 0; i < n; i++) cin >> arr[i];
    // for (int i = 0; i < n; i++)
    //  for (int j = 0; j < m; j++) 
    //  arr2[j] += arr[i][j];
    for (int j = 0; j < m; j++)
     for (int i = n-1; i >= 0; i--)
     arr2[j] += arr[i][j];
    // for (int i = 0; i < n; i++) {
    //     for (int j = 0; j < m; j++) cerr << arr[i][j];
    //     cerr << "\n";
    // }
    // cerr << "\n";
    // for (int i = 0; i < m; i++) {
    //     for (int j = 0; j < n; j++) cerr << arr2[i][j];
    //     cerr << "\n";
    // }
    // cerr << "\n";
    n2 = 1;
    while (arr[n2][1] != '#') n2++;
    n2--;
    m2 = 1;
    while (arr[1][m2] != '#') m2++;
    m2--;
    debug(yellow, n2, m2);
    int scr = 0;
    // for (int i = 1; i < n; i++) {
    //     for (int j = 1; j < m; j++)
    //         cerr << arr[i][j];
    //     cerr << "\n";   
    // }
    for (int i = 1; i < n; i++)
     for (int j = 1; j < m; j++)
     if(arr[i - 1][j] == '#' && arr[i][j-1] == '#' && arr[i][j] != '#') {
        scr += unique(i, j);
        // cerr << "\n";
    }
    cout << scr << "\n";
}

signed main() {
    // asrt(maxn + 0 != 0);
    // if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
