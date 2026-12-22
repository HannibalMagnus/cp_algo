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

pii suns[maxn + 5];

vector <ll> arms;

string find(ll x, ll y) {
    string s;
    for (ll i: arms) {
        auto change = [&](ll &a, char inc, char dec) {
            if (a < 0) {
                a += i;
                return inc;
            } else {
                a -= i;
                return dec;
            }
        };
        if (abs(x) > abs(y)) s.push_back(change(x, 'L', 'R'));
        else s.push_back(change(y, 'D', 'U'));
    }
    return s;
}

void solve() {
    int n;
    cin >> n;
    ll mx_sum = 0;
    int parity;
    for (int i = 1; i <= n; i++) {
        ll x, y;
        cin >> x >> y;
        if (i == 1) parity = (x + y + llinf) % 2;
        else if (abs(x + y) % 2 != parity) {
            cout << "-1\n";
            exit(0);
        }
        mx_sum = max(mx_sum, abs(x) + abs(y));
        suns[i] = {x, y};
    }

    if (mx_sum == 0) {
        cout << "2\n814 814\n";
        while (n--) cout << "UD\n";
        exit(0);
    }

    ll p = 1;
    while (p <= mx_sum) {
        arms.push_back(p);
        p *= 2;
    }
    arms.push_back(p);
    arms = {rev(arms)};
    if (!parity) arms.push_back(1);
    cout << arms.size() << "\n";
    for (ll i: arms) cout << i << " ";
    cout << "\n";

    for (int i = 1; i <= n; i++) {
        auto [x, y] = suns[i];
        cout << find(x, y) << "\n";
    }
}   

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
