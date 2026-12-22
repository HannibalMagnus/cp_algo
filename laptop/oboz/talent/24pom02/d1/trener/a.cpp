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

map<string, ll> dp;

void set_dp(string s) {
    string s1 = s, s2 = s;
    s1.pop_back();
    s2 = {s2.rbegin(), s2.rend()};
    s2.pop_back();
    s2 = {s2.rbegin(), s2.rend()};
    dp[s] += dp[s1];
    if (s1 != s2) dp[s] += dp[s2];
    dp[s] %= mod7;
}

void solve() {
    int n, k;
    cin >> n >> k;
    string s;
    for (int j = 1; j <= k; j++) {
        cin >> s;
        dp[s]++;
    }
    for (int i = 2; i < n; i++) 
     for (int j = 1; j <= k; j++) {
        cin >> s;
        set_dp(s);
    }
    ll scr = 0;
    for (int j = 1; j <= k; j++) {
        cin >> s;
        if (!dp[s]) set_dp(s);
        scr += dp[s];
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