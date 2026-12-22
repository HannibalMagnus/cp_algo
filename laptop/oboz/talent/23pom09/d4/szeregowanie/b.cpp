#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <unordered_map>
#include <assert.h>
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/trie_policy.hpp>
//using namespace __gnu_pbds
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/trie_policy.hpp>

using namespace __gnu_pbds;
using namespace std;

template<class A, class B>
ostream& operator<<(ostream& o, const pair<A, B>& p) {
    return o << '(' << p.first << ", " << p.second << ')';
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
#define maxn 100'000
typedef long long ll;
typedef long double ld;

ll choose_w[maxn + 5];
ll choose_p[maxn + 5];

void solve() {
    int n, m;
    scanf("%d%d", &n, &m);
    assert(m == 1);
    ll p = 0, w = 0;
    string s;
    cin >> s;
    for (char c: s) {
        if (c == 'P') p++;
        if (c == 'W') w++;
    }
    choose_w[0] = choose_p[0] = 1;
    ll scr1 = 1, scr2 = 1;
    for (int i = 1; i <= w; i++) {
        choose_w[i] = choose_w[i - 1] * (w - i + 1);
        choose_w[i] %= mod7;
        scr1 += choose_w[i];
        scr1 %= mod7;
    }
    for (int i = 1; i <= p; i++) {
        choose_p[i] = choose_p[i - 1] * (p - i + 1);
        choose_p[i] %= mod7;
        scr2 += choose_p[i];
        scr2 %= mod7;
    }
    printf("%lld\n", (scr1 * scr2 - 1) % mod7);
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    int t = 1;
    while (t--) solve();
}
