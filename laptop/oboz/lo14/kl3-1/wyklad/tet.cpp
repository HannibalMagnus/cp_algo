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
#define maxn
typedef long long ll;
typedef long double ld;

class Tree {
    int base;
    vector <int> T;
    vector <int> lz;

    void lazy(int v) {
        T[v] = max(T[v],lz[v]);
        if (v < base) {
            lz[2 * v] = max(lz[2 * v], lz[v]);
            lz[2 * v + 1] = max(lz[2 * v + 1], lz[v]);
        }
    }

    int a, b, c;

    int upd(int v, int l, int r) {
        lazy(v);
        if (r < a || l > b) return T[v];
        if (a <= l && r <= b) {
            lz[v] = c;
            lazy(v);
            return T[v];
        }
        int mid = (l + r) / 2;
        return T[v] = max(upd(2 * v, l, mid), upd(2 * v + 1, mid + 1, r));
    }

    int que(int v, int l, int r) {
        lazy(v);
        if (r < a || l > b) return -inf;
        if (a <= l && r <= b) return T[v];
        int mid = (l + r) / 2;
        return max(que(2 * v, l, mid), que(2 * v + 1, mid + 1, r));
    }

    public:

    Tree (int set_base = 0) {
        base = set_base;
        T.resize(base << 1, 0);
        lz.resize(base << 1, 0);
    }

    void resize(int set_base) {
        base = set_base;
        T.resize(base << 1, 0);
        lz.resize(base << 1, 0);
    }

    void update(int l, int r, int val) {
        a = l, b = r, c = val;
        upd(1, 0, base - 1);
    }

    int query(int l, int r) {
        a = l, b = r;
        return que(1, 0, base - 1);
    }
};

template <int base>
class Tree2D {
    Tree T[base << 1];
    vector <tuple <int, int, int> > lz[base << 1];
    void lazy(int v, int _size) {
        for (auto [l, r, val]: lz[v]) T[v].update(l, r, val);
        int mid = _size / 2;
        if (v < base)
         for (auto [l, r, val]: lz[v]) {
            if (l < mid) lz[2 * v].push_back({l, min(r, mid - 1), val});
            if (r >= mid) lz[2 * v + 1].push_back({max(l - mid, 0), r - mid, val});
        }
        lz[v].clear();
    }
    
};

void solve() {

}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
