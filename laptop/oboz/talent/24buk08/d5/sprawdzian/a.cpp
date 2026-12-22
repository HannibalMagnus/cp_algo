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
#define maxn 16
typedef long long ll;
typedef long double ld;

ll d[maxn + 5];

ll gcd(ll a, ll b) {return (b == 0)? a : gcd(b, a % b);}

ll power(ll a, ll b) {return (b == 0)? 1 : (b & 1)? (power(a, b-1) * a) % mod : power((a * a) % mod, b / 2);}

ll four_russians(ll a, ll b, ll m) {
    ll scr = 0;
    while (b > 0) {
        if (b & 1) scr += a;
        b >>= 1;
        a <<= 1;
        if (a > m) return -1;
    }
    return scr;
}

ll lcm(ll a, ll b, ll m) {return four_russians(a, b / gcd(a, b), m);}

ll prop(int n, int mask, ll m) {
    ll lcm2 = 1;
    ll possibilities = 1;
    for (int i = 0; i < n; i++) 
     if (mask & (1 << i)) {
        lcm2 = lcm(lcm2, d[i], m);
        if (lcm2 == -1) return 0;
        possibilities = (possibilities * (m / d[i])) % mod;
    }
    return ((m / lcm2) * power(possibilities, mod - 2)) % mod;
}


int bitcount(int i) {
    int scr = 0;
    while (i > 0) {
        scr += i & 1;
        i >>= 1;
    }
    return scr;
}

void solve() {
    int n;
    ll m;
    cin >> n >> m;
    for (int i = 0; i < n; i++) cin >> d[i];
    ll scr = 0;
    for (int i = 0; i < (1 << n); i++) {
        scr += (bitcount(i) & 1)? (-prop(n, i, m)) : (prop(n, i, m));
    }
    cout << scr << "\n";
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
