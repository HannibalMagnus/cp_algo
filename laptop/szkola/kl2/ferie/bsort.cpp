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
#define maxn 500'000
typedef long long ll;
typedef long double ld;

template <int base>
class Tree {
    unordered_map <int, int> T;
    public:
    void update(int x, int val) {
        x += base;
        T[x] += val;
        while (x > 1) {
            x >>= 1;
            T[x] = T[2 * x] + T[2 * x + 1];
        }
    }
    int query(int a, int b) {
        a += base; b += base;
        int scr = 0;
        while (a <= b) {
            if (a % 2 == 1) scr += T[a];
            if (b % 2 == 0) scr += T[b];
            a = (a + 1) / 2;
            b = (b - 1) / 2;
        }
        return scr;
    }
};

template <int base>
class Tree2 {
    int T[base << 1];
    public:
    void update(int x, int val) {
        x += base;
        T[x] = val;
        while (x > 1) {
            x >>= 1;
            T[x] = max(T[2 * x], T[2 * x + 1]);
        }
    }
    int query(int a, int b) {
        a += base; b += base;
        int scr = 0;
        while (a <= b) {
            if (a % 2 == 1) scr = max(scr, T[a]);
            if (b % 2 == 0) scr = max(scr, T[b]);
            a = (a + 1) / 2;
            b = (b - 1) / 2;
        }
        return scr;
    }
};

Tree <1 << 30> T;
Tree2 <1 << 20> T2;
int arr[maxn + 5];

void solve() {
    int n, q;
    scanf("%d%d", &n, &q);
    for (int i = 0; i < n; i++) {
        int x;
        scanf("%d", &x);
        arr[i] = x;
        T.update(x, 1);
    }
    for (int i = 0; i < n; i++) {
        int x = T.query(0, arr[i] - 1);
        debug(i, arr[i], x);
        T2.update(i, i - x);
    }
    debug(T2.query(0, n - 1));
    while (q--) {
        int x, val;
        scanf("%d%d", &x, &val);
        T.update(arr[x], -1);
        arr[x] = val;
        T.update(arr[x], 1);
        int y = T.query(0, val - 1);
        debug(x, val, y);
        T2.update(x, x - y);
        printf("%d\n", T2.query(0, n - 1));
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
