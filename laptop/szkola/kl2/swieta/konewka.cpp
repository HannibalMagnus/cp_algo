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

pii operator+(const pii &a, const pii &b) {
    return {a.first + b.first, a.second + b.second};
}
void operator+=(pii &a, const pii &b) {
    a = a + b;
}

template <int base>
class Tree {
    pair <int, int> T[base << 1];
    pair <int, int> lz[base << 1];
    void lazy(int v) {
        T[v] += lz[v];
        if (v < base) {
            lz[2 * v] += lz[v];
            lz[2 * v + 1] += lz[v];
            // debug("propagate lazy");
        }
        lz[v] = {0, 0};
    }
    int a, b;
    pair <int, int> c;
    pair <int, int> upd(int v = 1, int low = 0, int high = base - 1) {
        debug(v, low, high, T[v]);
        lazy(v);
        if (a <= low && high <= b) {
            lz[v] = c;
            lazy(v);
            debug(v, low, high, T[v], c);
            return T[v];
        }
        if (b < low || high < a) return T[v];
        int mid = (low + high) / 2;
        T[v] = max(upd(2 * v, low, mid), upd(2 * v + 1, mid + 1, high));
        debug(v, low, high, T[v]);
        return T[v];
    }
    pair <int, int> que(int v = 1, int low = 0, int high = base - 1) {
        debug(v, low, high, T[v]);
        lazy(v);
        if (a <= low && high <= b) return T[v];
        if (high < a || b < low) return {0, 0};
        int mid = (low + high) / 2;
        return max(que(2 * v, low, mid), que(2 * v + 1, mid + 1, high));
    }
    public:
    void update(int left, int right, pair <int, int> value) {
        a = left; b = right; c = value;
        upd();
    }
    pair <int, int> query(int left, int right) {
        a = left; b = right;
        return que();
    }
};

template <int base>
class Tree2 {
    int T[base << 1];
    public:
    void update(int x, int val) {
        x += base;
        while (x > 0) {
            T[x] += val;
            x /= 2;
        }
    }
    int query(int a, int b) {
        a += base; b += base;
        int sum = 0;
        while (a <= b) {
            if (a % 2 == 1) sum += T[a];
            if (b % 2 == 0) sum += T[b];
            a = (a + 1) / 2;
            b = (b - 1) / 2;
        }
        return sum;
    }
};

Tree <1 << 19> T1;
Tree2 <1 << 19> T2;

void pre_process(int n) {
    for (int i = 0; i < n; i++) {
        int val;
        scanf("%d", &val);
        T1.update(i, i, {val, i});
        debug(i, T1.query(i, i));
    }
}

void mature(int n, int k) {
    auto x = T1.query(0, n - 1);
    debug(x);
    int prev_i = -1;
    while (x.first >= k) {
        int i = x.second;
        assert(prev_i != i);
        prev_i = i;
        T1.update(i, i, {-inf, -inf});
        T2.update(i, 1);
        x = T1.query(0, n - 1);
        debug(x);
    }
}

void solve() {
    int n, k, queries;
    scanf("%d%d%d", &n, &k, &queries);
    pre_process(n);
    bool prev_parity = true;
    while (queries--) {
        int type;
        scanf("%d", &type);
        if (type == 0) {
            int a, b;
            scanf("%d%d", &a, &b);
            T1.update(a, b, {1, 0});
        } else if (type == 1) {
            mature(n, k);
            int p, q, r, s;
            scanf("%d%d%d%d", &p, &q, &r, &s);
            int scr = -1;
            if (!prev_parity) scr = T2.query(p, q);
            else scr = T2.query(r, s);
            prev_parity = scr & 1;
            printf("%d\n", scr);
        } else assert(false);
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
