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
//#define DEBUG
#ifdef DEBUG
#define fastio()
#define debug(x...) cerr << "[" #x "]: ", [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << '\n'
#define asrt(x) if (!(x)) { cerr << "Check failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
#define asrt(x)
#endif
#define pii pair<int,int>
#define inf 2'000'000'000
#define llinf 8'000'000'000'000'000'000
#define mod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define eps 0.00000000001
#define all(x) x.begin(),x.end()
#define decrease(x) x,vector<x>,greater<x>
#define maxn
typedef long long ll;
typedef long double ld;

template <int base>
class Tree {
    pii T[base << 1];
    public:
    void update(int x, pii val) {
        x += base;
        T[x] = val;
        while (x > 1) {
            x >>= 1;
            T[x] = max(T[2 * x], T[2 * x + 1]);
        }
    }
    pii query(int a, int b) {
        a += base;
        b += base;
        pii scr = T[a];
        while (a <= b) {
            scr = max({scr, T[a], T[b]});
            a = (a + 1) / 2;
            b = (b - 1) / 2;
        }
        return scr;
    }
};

Tree <1 << 19> T1, T2;

void solve() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        T1.update(i, {x, i});
        T2.update(i, {-x, i});
    }
    int q;
    cin >> q;
    while (q--) {
        int l, r;
        cin >> l >> r;
        auto [v1, i1] = T1.query(l, r);
        auto [v2, i2] = T2.query(l, r);
        if (v1 == -v2) cout << "-1 -1\n";
        else cout << i1 << " " << i2 << "\n";
    }
    cerr << "\n";
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    cin >> t;
    while (t--) solve();
}
