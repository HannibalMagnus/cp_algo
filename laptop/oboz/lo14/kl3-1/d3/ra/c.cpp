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
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
#endif
#ifdef LOCAL
#define asrt(x) if (!(x)) { cerr << "Assertion failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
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
#define maxn 1'000
typedef long long ll;
typedef long double ld;

pair <ll, ll> suns[maxn + 5];

vector <ll> arms;

pair <ll, ll> pos(vector <ll> &arms, string &s) {
    assert(s.size() == arms.size());
    ll x = 0, y = 0;
    for (int i = 0; i < s.size(); i++) {
        switch (s[i]) {
            case 'U':
                y+=arms[i];
                break;
            case 'D':
                y-=arms[i];
                break;
            case 'L':
                x-=arms[i];
                break;
            case 'R':
                x+=arms[i];
                break;
            default:
                assert(false);
        }
    }
    return {x, y};
}

void solve() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> suns[i].first >> suns[i].second;
    int m;
    cin >> m;
    arms.resize(m);
    for (ll &i: arms) cin >> i;
    for (int i = 1; i <= n; i++) {
        string s;
        cin >> s;
        assert(suns[i] == pos(arms, s));
    }
    cout << "OK\n";
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
