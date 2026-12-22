#include <bits/stdc++.h>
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
#define inf 2'000'000'000
#define llinf 8'000'000'000'000'000'000
#define mod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define eps 0.00000000001
#define all(x) x.begin(),x.end()
#define rev(x) x.rbegin(),x.rend()
#define decrease(x) x,vector<x>,greater<x>
#define maxn
typedef long long ll;
typedef long double ld;

int cnt[30];

void solve() {
    int n;
    cin >> n;
    string s;
    cin >> s;
    ld mn = 1;
    for (int k = 1; k <= min(26, n); k++) {
        int variety = 0;
        int start = 0;
        for (int i = 0; i < n; i++) {
            int x = s[i] - 'a';
            debug(x, cnt[x]);
            if (cnt[x] == 0) variety++;
            cnt[x]++;
            while (variety > k) {
                x = s[start] - 'a';
                cnt[x]--;
                debug(' ', x, cnt[x]);
                if (cnt[x] == 0) variety--;
                start++;
            }
            debug(k, start, i);
            mn = min(mn, (ld)k / (i - start + 1));
        }
        for (int i = 0; i < 26; i++) cnt[i] = 0;
    }
    cout << mn * 100 << "\n";
}

signed main() {
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
