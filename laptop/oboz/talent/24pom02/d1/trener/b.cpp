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
#define debug(x...) cerr << "[conv(" #x ")]: ", [conv()](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << '\n'
#define asrt(x) if (!(x)) { cerr << "Check failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
#define asrt(x)
#endif
#define pii pair<int,int>
#define inf 2'000'000'000
#define llinf 8'000'000'000'000'000'000
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define eps 0.00000000001
#define all(x) x.begin(),x.end()
#define decrease(x) x,vector<x>,greater<x>
#define maxn
typedef long long ll;
typedef long double ld;

unordered_map<ll, ll> dp;

ll pow(ll a, int b) {
    if (b == 0) return 1;
    if (b & 1) return (pow(a, b - 1) * a) % mod7;
    return pow((a * a) % mod7, b / 2);
}

const int p = 29;
ll make_hash(string s) {
    ll h = 0;
    for (auto c: s)
     h = (h * p + c - 'a' + 1) % mod7;
    return h;
}

ll conv(ll h, int l) {
    return (h << 20) + l;
}

inline void prop_dp(string s) {
    ll h = make_hash(s);
    int l = s.size();
    dp[conv(h, l)] %= mod7;
    for (int i = 1; i <= 26; i++) {
        ll h1 = (h * p + i) % mod7;
        ll h2 = (h + i * pow(p, l)) % mod7;
        dp[conv(h1, l + 1)] += dp[conv(h, l)];
        if (h1 != h2) dp[conv(h2, l + 1)] += dp[conv(h, l)];
    }
}

void solve() {
    int n, k;
    cin >> n >> k;
    string s;
    for (int j = 1; j <= k; j++) {
        cin >> s;
        dp[conv(make_hash(s), 1)] = 1;
        prop_dp(s);
    }
    for (int i = 2; i < n; i++)
     for (int j = 1; j <= k; j++) {
        cin >> s;
        prop_dp(s);
    }
    ll scr = 0;
    for (int j = 1; j <= k; j++) {
        cin >> s;
        scr += dp[conv(make_hash(s), n)];
    }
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