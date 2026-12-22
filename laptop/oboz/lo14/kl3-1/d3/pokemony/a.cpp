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
#define maxn 100'000
typedef long long ll;
typedef long double ld;

struct Node {
    ll pp, mm, pm, mp;
    Node(ll set_pp = 0, ll set_mm = 0, ll set_pm = 0, ll set_mp = 0) {
        pp = set_pp;
        mm = set_mm;
        pm = set_pm;
        mp = set_mp;
    }
    Node operator+(const Node& o) const {
        return Node(
            max({pp, o.pp, pm + o.pp, pp + o.mp}),
            max({mm, o.mm, mp + o.mm, mm + o.pm}),
            max({pm, o.pm, pm + o.pm, pp + o.mm}),
            max({mp, o.mp, mp + o.mp, mm + o.pp})
        );
    }
};

template <int base>
class Tree {
    Node T[base << 1];
    int base2 = base;
    public:
    void resize(int new_size) {
        base2 = 1 << bits(new_size);
        fill(T, T + (base2 << 1), Node());
    }
    void update(int x, Node val) {
        x += base2;
        T[x] = val;
        while (x >>= 1) T[x] = T[x << 1] + T[x << 1 | 1];
    }
    ll query() {
        return T[1].pp;
    }
};

Tree <1 << 20> T;

int arr[maxn + 5];

void solve() {
    int n, q;
    cin >> n >> q;
    T.resize(n);
    for (int i = 1; i <= n; i++) {
        cin >> arr[i];
        T.update(i, Node(arr[i], -arr[i], 0, 0));
    }
    cout << T.query() << "\n";
    while (q--) {
        int l, r;
        cin >> l >> r;
        swap(arr[l], arr[r]);
        T.update(l, Node(arr[l], -arr[l], 0, 0));
        T.update(r, Node(arr[r], -arr[r], 0, 0));
        cout << T.query() << "\n";
    }
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    cin >> t;
    while (t--) solve();
}
