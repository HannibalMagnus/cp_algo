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
#define maxn 1'000'000
typedef long long ll;
typedef long double ld;

template <int base>
class Tree {
    int T[base << 1];
    int kth_descend(int v, int l, int r, int k) {
        if (l == r) return l;
        // debug(v, l, r, k);
        int mid = (l + r) / 2;
        if (T[2 * v] < k) return kth_descend(2 * v + 1, mid + 1, r, k - T[2 * v]);
        return kth_descend(2 * v, l, mid, k);
    }
    int kth_ascend(int v, int l, int r, int k, int bad_sum) {
        // debug(v, l, r, k, bad_sum);
        if (l == r && T[v] - bad_sum == k) return l;
        int mid = (l + r) / 2;
        if (T[v] - bad_sum >= k) return kth_descend(2 * v + 1, mid + 1, r, k - (T[2 * v] - bad_sum));
        if (v % 2 == 0) return kth_ascend(v / 2, l, 2 * r - l + 1, k, bad_sum);
        return kth_ascend(v / 2, 2 * l - r - 1, r, k, bad_sum + T[v - 1]);
    }
    public:
    void update(int x, int val) {
        x += base;
        T[x] = val;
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
            a = (a + 1) >> 1;
            b = (b - 1) >> 1;
        }
        return scr;
    }
    int dance(int start, int k) {
        int x = query(start, base - 1);
        if (x < k) {
            debug(x, k - x);
            return kth_ascend(base, 0, 0, k - x, 0);
        }
        debug(start, k);
        return kth_ascend(start + base, start, start, k, 0);
    }
    void print(int n) {
        for (int i = 1; i <= n; i++)
         if (T[i + base] == 1)
         printf("%d ", i);
    }
};

Tree <1 << 20> T;

int arr[maxn + 5];

void solve() {
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        scanf("%d", &arr[i]);
        T.update(i, 1);
    }
    int remaining = n;
    int ind = 1;
    while (remaining > 3) {
        int jump = (arr[ind] - 1) % remaining + 1;
        int dead = (jump == 0)? ind: T.dance(ind, jump);
        debug(ind, dead, arr[ind], remaining);
        T.update(dead, 0);
        ind = T.dance(dead, 1);
        remaining--;
    }
    T.print(n);
    printf("\n");
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
