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
#define asrt(x) if (!(x)) { cerr << "Assertion failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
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
#define maxn 200'000
typedef long long ll;
typedef long double ld;

char other(char a, char b) {
    if (a > b) swap(a,b);
    if (a == '1' && b == '2') return '3';
    if (a == '1' && b == '3') return '2';
    return '1';
}

void solve_for_cycle(string s, int shift) {
    vector <int> res;
    int n = s.size();
    for (int i = 0; i < n - 3; i++) {
        if (s[i] == s[i + 1]) return;
        s[i + 1] = other(s[i], s[i + 1]);
        res.push_back(s[i + 1] - '0');
    }
    if (s[n - 1] != s[n - 2] && s[n - 2] != s[n - 3] && s[n - 3] != s[n - 1]) {
        cout << "TAK\n";
        // for (int i = 0; i < (int)res.size(); i++)
        //  cout << shift % n + 1 << " " << (i + 2) % n + 1 << " " << res[i] << "\n";
        exit(0);
    }
}

void solve() {
    int n;
    cin >> n;
    string s;
    cin >> s;
    s += s;
    for (int i = 0; i < n; i++) solve_for_cycle(s.substr(i, n), i);
    cout << "NIE\n";
}

signed main() {
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
