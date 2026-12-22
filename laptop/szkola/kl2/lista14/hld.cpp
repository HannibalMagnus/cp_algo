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
#define maxn 500'000
typedef long long ll;
typedef long double ld;

template <int base>
class Tree {
    ll T[base << 1];
    ll lz[base << 1];
    void lazy(int v, int l, int r) {
        T[v] += lz[v] * (r - l + 1);
        if (v < base) {
            lz[2 * v] += l[v];
            lz[2 * v + 1] += l[v];
        }
        lz[v] = 0;
    }
    int a, b, c;
    void upd(int v = 1, int l = 0, int r = base - 1) {
        lazy(v, l, r);
        if (l > b || a > r) return;
        if (a <= l && r <= b) {
            lz[v] = c;
            lazy(v, l, r);
            return;
        }
        int mid = (l + r) / 2;
        upd(2 * v, l, mid);
        upd(2 * v, mid + 1, r);
        T[v] = T[2 * v] + T[2 * v + 1];
    }
    ll que(int v = 1, int l = 0, int r = base - 1) {
        lazy(v, l, r);
        if (l > b || a > r) return 0;
        if (a <= l && r <= b) return T[v];
        int mid = (l + r) / 2;
        return que(2 * v, l, mid) + que(2 * v + 1, mid + 1, r);
    }
    public:
    void update(int left, int right, int val) {
        a = left;
        b = right;
        c = val;
        upd();
    }
    ll query(int left, int right) {
        a = left;
        b = right;
        return que();
    }
};

namespace hld {

    vector <int> g[maxn + 5];
    int jp2[30][maxn + 5];
    int depth[maxn + 5];
    int size[maxn + 5];

    void dfs(int v, int f = -1) {
        size[v] = 1;
        jp2[0][v] = (f > 0)? f : v;
        for (int i: g[v]) {
            depth[i] = depth[v + 1];
            dfs(i, v);
            size[v] += size[i];
        }
    }

    void set_jp(int n) {
        for (int i = 1; i < 30; i++)
         for (int j = 1; j <= n; j++)
         jp2[i][j] = jp2[i - 1][jp2[i - 1][j]];
    }

    int pre[maxn + 5];
    int pre_cnt = 1;
    void set_pre(int v) {
        pre[v] = pre_cnt++;
        for (int i = 0; i < )
    }
}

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
