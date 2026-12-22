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

const int base = 1 << 4;
template <class T>
class Tree {
    T neutral;
    T arr[base << 1];
    T lazy[base << 1];
    void push_lazy(int v, int l, int r) {
        if (v < base) {
            lazy[2 * v] += lazy[v];
            lazy[2 * v + 1] += lazy[v];
        }
        arr[v] += lazy[v] * (r - l + 1);
        lazy[v] = neutral;
        debug(v, arr[v]);
    }
    int a, b;
    T c;
    T upd(int v = 1, int low = 0, int high = base - 1) {
        push_lazy(v, low, high);
        debug(low, high, v, arr[v]);
        if (a <= low && high <= b) {
            debug('a');
            lazy[v] += c;
            push_lazy(v, low, high);
            return arr[v];
        }
        if (high < a || b < low) return neutral;
        int mid = (low + high) >> 1;
        debug('b');
        arr[v] = upd(2 * v, low, mid) + upd(2 * v + 1, mid + 1, high);
        debug(arr[v], v);
        return arr[v];
    }
    T que(int v = 1, int low = 0, int high = base - 1) {
        push_lazy(v, low, high);
        debug(low, high, v, arr[v]);
        if (a <= low && high <= b) return arr[v];
        if (high < a || b < low) return neutral;
        int mid = (low + high) >> 1;
        return que(2 * v, low, mid) + que(2 * v + 1, mid + 1, high);
    }
    public:
    Tree(T set_neutral) {
        neutral = set_neutral;
        for (int i = 0; i < 2 * base; i++) {
            arr[i] = neutral;
            lazy[i] = neutral;
        }
    }
    void update(int l, int r, T val) {
        a = l; b = r; c = val;
        debug(a, b, c);
        upd();
    }
    T query(int l, int r) {
        a = l; b = r;
        return que();
    }
};

Tree <int> T(0);

void solve() {
    T.update(1, 5, 3);
    cerr << "\n\n";
    T.update(3, 7, 2);
    cerr << "\n\n";
    printf("%d\n", T.query(2, 4));
    cerr << "\n\n";
    T.update(6, 8, -1);
    cerr << "\n\n";
    printf("%d\n", T.query(1, 10));
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //scanf("%d", &t);
    while (t--) solve();
}
