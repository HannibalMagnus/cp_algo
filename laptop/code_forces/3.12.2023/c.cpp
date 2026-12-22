#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <map>
#include <assert.h>
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/trie_policy.hpp>
//using namespace __gnu_pbds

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
#define maxn 200'000
typedef long long ll;
typedef long double ld;

ll gcd(ll a, ll b) {
    return (b == 0)? a : gcd(b, a % b);
}

void solve() {
    int n;
    scanf("%d", &n);
    vector <ll> arr(n);
    for (int i = 0; i < n; i++) scanf("%lld", &arr[i]);
    sort(all(arr));
    ll mn = arr[0], mx = arr[n - 1];
    ll grand_gcd = 0;
    for (int i = 0; i < n; i++) grand_gcd = gcd(grand_gcd, arr[i] - mn);
    if (grand_gcd == 0) {
        printf("1\n");
        return;
    }
    ll scr = 0;
    for (int i = 0; i < n; i++) scr += (mx - arr[i]) / grand_gcd;
    int idx = n - 1;
    ll x = mx;
    while (idx >= 0) {
        if (arr[idx] != x) break;
        x -= grand_gcd;
        idx--;
    }
    scr += (mx - x) / grand_gcd;
    printf("%lld\n", scr);
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    scanf("%d", &t);
    while (t--) solve();
}
