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
#define asrt(x) if (!(x)) { cerr << "Assertion failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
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
#define maxn
typedef long long ll;
typedef long double ld;

template <int base>
class Tree {
    ll T[base << 1];
    ll lz[base << 1];
    void lazy(int v) {
        T[v] += lz[v];
        if (v < base) {
            lz[2 * v] += lz[v];
            lz[2 * v + 1] += lz[v];
        }
        lz[v] = 0;
    }
    int a, b, c;
    void upd(int v = 1, int l = 0, int r = base - 1) {
        lazy(v);
        if (l > b || a > r) return;
        if (a <= l && r <= b) {
            lz[v] = c;
            lazy(v);
            return;
        }
        int mid = (l + r) / 2;
        upd(2 * v, l, mid);
        upd(2 * v + 1, mid + 1, r);
        T[v] = min(T[2 * v], T[2 * v + 1]);
    }
    ll que(int v = 1, int l = 0, int r = base - 1) {
        lazy(v);
        if (l > b || a > r) return llinf;
        if (a <= l && r <= b) return T[v];
        int mid = (l + r) / 2;
        return min(que(2 * v, l, mid), que(2 * v + 1, mid + 1, r));
    }
    public:
    void update(int left, int right, int d) {
        a = left;
        b = right;
        c = d;
        upd();
    }
    ll query(int left, int right) {
        a = left;
        b = right;
        return que();
    }
};

Tree < 1<<20 > T;

void solve() {
    int q;
    cin >> q;
    while (q--) {
        string s;
        cin >> s;
        if (s == "update") {
            int a, b, c;
            cin >> a >> b >> c;
            debug(a, b, c);
            T.update(a - 1, b - 1, c);
        } else {
            int a, b;
            cin >> a >> b;
            debug(a, b);
            cout << T.query(a - 1, b - 1) << "\n";
        }
    }
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
