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
#define maxn 1'000
typedef long long ll;
typedef long double ld;

ll fact[maxn + 5];
ll rev_fact[maxn + 5];

ll pow(ll a, int b) {
    return (b == 0)? 1 : (a == 0)? 0 : (b & 1)? (a * pow(a, b - 1)) % mod7 : pow((a * a) % mod7, b / 2);
}

ll newt(int n, int k) {
    if (k > n) {
        debug(n, k);
        return 0;
    }
    return (((fact[n] * rev_fact[k]) % mod7) * rev_fact[n - k]) % mod7;
}

ll solve_for_x(int n, int m, int k, int l, int x) {
    ll perms = (newt(l, x) * newt(k - l, l - x)) % mod7;
    ll scr = (perms * pow(x, ((ll)(n-2) * m) % mod7)) % mod7;
    debug(l, x, perms, scr);
    return scr;
}

ll solve_for_l(int n, int m, int k, int l) {
    ll perms = (pow(l, n) - (pow(l - 1, n) * l) % mod7 + mod7) % mod7;
    perms = (((perms * perms) % mod7) * newt(k, l)) % mod7;
    ll scr = 0;
    for (int x = 0; x <= l; x++) scr += solve_for_x(n, m, k, l, x);
    scr %= mod7;
    debug(l, scr, perms);
    return (scr * perms) % mod7;
}

void solve() {
    int n, m, k;
    cin >> n >> m >> k;
    fact[0] = rev_fact[0] = 1;
    for (int i = 1; i <= max(n, k); i++) {
        fact[i] = (fact[i - 1] * i) % mod7;
        rev_fact[i] = pow(fact[i], mod7 - 2);
    }
    // debug(newt(3, 1), 2 * rev_fact[2], fact[3]);
    ll scr = 0;
    for (int l = 1; l <= n; l++) scr += solve_for_l(n, m, k, l);
    cout << scr % mod7 << "\n";
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //scanf("%d", &t);
    while (t--) solve();
}
