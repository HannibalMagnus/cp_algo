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

vector <tuple <int, int, int> > find(string s) {
    if (s.size() == 3) {
        if (s[0] != s[1] && s[1] != s[2] && s[2] != s[0]) return {};
        return {{-1, -1, -1}};
    }
    for (int i = 0; i < (int)s.size() - 1; i++) 
     if (s[i] != s[i + 1]) {
        string s2;
        for (int j = 0; j < i; j++) s2.push_back(s[j]);
        s2.push_back(other(s[i], s[i + 1]));
        for (int j = i + 2; j < (int)s.size(); j++) s2.push_back(s[j]);
        auto t = find(s2);
        if (t.size() == 1)
         if (get<0>(t[0]) == -1)
         continue;
        for (auto &[a, b, c]: t) {
            if (a >= i + 2) a++;
            if (b >= i + 2) b++;
        }
        t.push_back({i + 1, i + 3, other(s[i], s[i + 1]) - '0'});
        return t;
    }
    return {{-1, -1, -1}};
}

void solve() {
    int n;
    string s;
    cin >> n >> s;
    auto t = find(s);
    if (get<0>(t[0]) == -1) cout << "NIE\n";
    else {
        cout << "TAK\n";
        for (auto &[a, b, c]: t) cout << a << " " << b << " " << c << "\n";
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
