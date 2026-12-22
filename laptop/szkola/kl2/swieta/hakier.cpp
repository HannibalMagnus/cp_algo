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

template <class T, int base>
class Tree {
    T arr[base << 1];
    public:
    void update(int x, int val) {
        x += base;
        arr[x] = val;
        while (x > 0) {
            x >>= 1;
            arr[x] = max(arr[2 * x], arr[2 * x + 1]);
        }
    }
    T query(int a, int b) {
        a += base; b += base;
        T scr = arr[a];
        while (a <= b) {
            scr = max({scr, arr[a], arr[b]});
            a = (a + 1) / 2;
            b = (b - 1) / 2;
        }
        return scr;
    }
};

Tree <ll, 1<<20> T;

int arr[2 * maxn + 5];
ll sump[2 * maxn + 5];

void solve() {
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        scanf("%d", &arr[i]);
        arr[n + i] = arr[i];
    }
    for (int i = 1; i <= 2 * n; i++) sump[i] = sump[i - 1] + arr[i];
    for (int i = n / 2; i <= 2 * n; i++) T.update(i, sump[i] - sump[i - n / 2]);
    ll mn = llinf;
    for (int i = 1; i <= n; i++) mn = min(mn, T.query(i + n / 2, i + n - 1));
    printf("%lld\n", sump[n] - mn);
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //scanf("%d", &t);
    while (t--) solve();
}
