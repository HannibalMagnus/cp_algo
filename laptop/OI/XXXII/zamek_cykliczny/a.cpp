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
#define maxn
typedef long long ll;
typedef long double ld;

int pow(int a, int b) {return (b==0)? 1 : a * pow(a, b-1);}

int check_trivial(string s) {
    bool b = s[0] == '1';
    for (int i = 1; i < (int)s.length(); i++) b &= s[i] == '0';
    if (b) return s.size() > 1;
    else return inf;
}

int make_9s(string s, bool overflow) {
    debug(s);
    int ind = s.size() - 1;
    while (s[ind] == '9') {
        ind--;
        if (ind < 0) return 0;
    }
    int scr = 0;
    for (int i = 0; i <= ind; i++) {
        if (s[i] != '0') scr += '9' - s[i] + ((i != (int)s.size() - 1) || overflow);
    }
    return scr;
}

int scr_for_overflow(string s, int overflow) {
    int suffix = 0, n = s.size();
    for (int i = max(0, n - overflow); i < n; i++) {
        suffix *= 10;
        suffix += s[i] - '0';
    }
    int missing = pow(10, overflow) - 1 - suffix;
    int cost9 = 0;
    if (overflow < (int)s.size()) cost9 =  make_9s({s.begin(), s.end() - overflow}, overflow);
    debug(cost9);
    return cost9 + missing;
}

void solve() {
    string s;
    cin >> s;
    int triv = check_trivial(s);
    if (triv <= 1) {
        cout << triv << "\n";
        return;
    }
    int mn = inf;
    for (int i = 0; i <= min(7, (int)s.size()); i++) {
        int x = scr_for_overflow(s, i);
        debug(i, x);
        mn = min(mn, x);
    }
    cout << mn + 2 << "\n";
    return;
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
