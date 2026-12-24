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

inline int gcd(int a, int b) {return (b == 0)? a : gcd(b, a % b);}

inline int euc(int a, int b, int& x, int& y) { // https://cp-algorithms.com/algebra/extended-euclid-algorithm.html
    x = 1, y = 0;
    static int x1 = 0, y1 = 1, a1 = a, b1 = b;
    x1 = 0, y1 = 1, a1 = a, b1 = b;
    while (b1) {
        static int q;
        q = a1 / b1;
        tie(x, x1) = make_tuple(x1, x - q * x1);
        tie(y, y1) = make_tuple(y1, y - q * y1);
        tie(a1, b1) = make_tuple(b1, a1 - q * b1);
    }
    return a1;
}

inline bool test_on(int d, int r, int n, int m) {
    static int x, y;
    static int g;
    g = euc(d, n, x, y);
    if (x < 0) x = n + x;
    static int cycles;
    cycles = x * (n / g);
    static int offset;
    offset = (cycles * r) % m;
    return gcd(offset, m) == 1;
}

inline bool test_corner(int d, int r, int n, int m) {
    static int goal;
    goal = d - 1;
    static int x, y;
    static int g;
    g = euc(d, n, x, y);
    if (x < 0) x = n + x;
    if (goal % g != 0) return false;
    static int cycles;
    cycles = x * (goal / g);
    static int offset;
    offset = (cycles * r) % m;
    return ((1 - offset + m) % gcd(m, r)) == 0;
}

inline bool test(int d, int r, int n, int m) {
    if (test_on(d, r, n, m)) return true;
    return test_corner(d, r, n, m);
}

void solve() {
    int n, m;
    cin >> n >> m;
    int d = gcd(n, m);
    if (d == 1) {
        cout << "2\nDP\n";
        return;
    }
    int d2 = d;
    while (true) {
        for (int i = 1; i < d; i++) {
            if (test(i, d - i, n, m)) {
                cout << d << "\n";
                for (int j = 1; j <= i; j++) cout << 'D';
                for (int j = 1; j <= d - i; j++) cout << 'P';
                cout << "\n";
                return;
            }
        }
        d++;
    }
    cout << "fhjkfdkhjfadskhj\n";
}

signed main() {
    asrt(maxn + 0 != 0);
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
