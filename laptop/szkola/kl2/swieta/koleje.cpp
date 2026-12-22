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
#define maxn 1000
typedef long long ll;
typedef long double ld;

template <int base>
class Tree {
    int T[base << 1];
    int lz[base << 1];
    void lazy(int v) {
        debug(v, T[v], lz[v]);
        T[v] += lz[v];
        if (v < base) {
            lz[2 * v] += lz[v];
            lz[2 * v + 1] += lz[v];
            // debug("propagate lazy");
        }
        lz[v] = 0;
    }
    int a, b, c;
    int upd(int v = 1, int low = 0, int high = base - 1) {
        debug(low, high, T[v], lz[v]);
        lazy(v);
        if (a <= low && high <= b) {
            lz[v] = c;
            lazy(v);
            return T[v];
        }
        if (b < low || high < a) return T[v];
        int mid = (low + high) / 2;
        return T[v] =  max(upd(2 * v, low, mid), upd(2 * v + 1, mid + 1, high));
    }
    int que(int v = 1, int low = 0, int high = base - 1) {
        debug(low, high, T[v], lz[v]);
        lazy(v);
        if (a <= low && high <= b) return T[v];
        if (high < a || b < low) return 0;
        int mid = (low + high) / 2;
        return max(que(2 * v, low, mid), que(2 * v + 1, mid + 1, high));
    }
    public:
    void update(int left, int right, int value = 0) {
        a = left; b = right; c = value;
        upd();
    }
    int query(int left, int right) {
        a = left; b = right;
        return que();
    }
    int operator[](int i) {
        update(i, i);
        return T[base + i];
    }
};

Tree <1 << 16> T;

void solve() {
    int n, m, q;
    scanf("%d%d%d", &n, &m, &q);
    while (q--) {
        int a, b, c;
        scanf("%d%d%d", &a, &b, &c);
        b--;
        int t = T.query(a, b);
        debug(a, b, c, t);
        if (t + c <= m) {
            T.update(a, b, c);
            printf("T\n");
        } else {
            printf("N\n");
        }
        // for (int i = 1; i <= n; i++) cerr << T[i] << "\n";
        // cerr << "\n";
    }
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //scanf("%d", &t);
    while (t--) solve();
}
