#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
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
#define maxn 1'000
typedef long long ll;
typedef long double ld;

vector <ll> get_lengths(int mx) {
    if (mx == 0) return {};
    vector <ll> res = {1};
    ll i = 1;
    while (mx > 0) {
        res.push_back(i);
        mx -= i;
        i *= 2;
    }
    return res;
}

string decode(int x, int len, char inc, char dec) {
    string s;
    while (x > 0) {
        if (x & 1) s.push_back(inc);
        else s.push_back(dec);
        debug(x, s);
        x >>= 1;
    }
    while ((int)s.size() < len - 1) s.push_back(dec);
    if ((int)s.size() < len) s.push_back(inc);
    // reverse(all(s));
    return s;
}

vector <ll> vx, vy;

string find(int x, int y) {
    bool neg_x = (x < 0);
    bool neg_y = (y < 0);
    bool x_odd = x & 1;
    bool y_odd = y & 1;
    x = (abs(x) | 1) ^ 1;
    y = (abs(y) | 1) ^ 1;
    string x_str = decode(x, vx.size(), (neg_x)?'L':'R', (neg_x)?'R':'L');
    string y_str = decode(y, vy.size(), (neg_y)?'D':'U', (neg_y)?'U':'D');
    string res = x_str + y_str;
    if (x_odd) res.push_back(neg_x? 'L' : 'R');
    if (y_odd) res.push_back(neg_y? 'D' : 'U');
    if (!x_odd && !y_odd) res += "RL";
    debug(x_str, y_str);
    debug(res);
    return res;
}

void solve() {
    int n;
    cin >> n;
    int parity;
    int mx_x = 0, mx_y = 0;
    vector <pii> suns(n);
    for (int i = 0; i < n; i++) {
        auto &[sx, sy] = suns[i];
        cin >> sx >> sy;
        int p = (sx + sy) & 1;
        if (i == 0) parity = p;
        else if (p != parity) {
            cout << "-1\n";
            return;
        }
        mx_x = max(mx_x, abs(sx));
        mx_y = max(mx_y, abs(sy));
    }
    if (n == 1) {
        auto [x, y] = suns[0];
        if (x == 0 && y == 0) {
            cout << "2\n814 814\nRL\n";
            return;
        }
        cout << ((int)(x != 0) + (y != 0)) << "\n";
        if (x != 0) cout << abs(x) << " ";
        if (y != 0) cout << abs(y) << " ";
        cout << "\n";
        if (x > 0) cout << "R";
        if (x < 0) cout << "L";
        if (y > 0) cout << "U";
        if (y < 0) cout << "D";
        cout << "\n";
        return;
    }
    vx = get_lengths(mx_x);
    vy = get_lengths(mx_y);
    debug(vx);
    debug(vy);
    int m = vx.size() + vy.size() + 1 + (!parity);
    cout << m << "\n";
    for (int i: vx) cout << i << " ";
    for (int i: vy) cout << i << " ";
    if (!parity) cout << "1 1";
    else cout << 1;
    cout << "\n";
    for (auto [x, y]: suns) cout << find(x, y) << "\n";
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
