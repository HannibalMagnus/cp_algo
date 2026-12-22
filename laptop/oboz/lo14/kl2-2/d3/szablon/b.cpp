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
#define maxn 2'000
typedef long long ll;
typedef long double ld;

vector <string> arr[maxn + 5];

bool equal(string s1, string s2) {
    if (s1.size() != s2.size()) return false;
    for (int i = 0; i < (int)s1.size(); i++)
     if (s1[i] != s2[i])
     if (s1[i] != '?' && s2[i] != '?')
     return false;
    return true;
}

void solve() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        int a;
        cin >> a;
        string s;
        cin >> s;
        arr[a].push_back(s);
    }
    int mx_scr = 1;
    for (int a = 1; a <= maxn; a++) {
        int m = arr[a].size();
        for (int i = 0; i < m; i++)
         for (int j = 0; j < i; j++) {
            string s = arr[a][i];
            int cnt = 0;
            for (int k = 0; k < a; k++)
             if (s[k] != arr[a][j][k]) {
                s[k] = '?';
                cnt++;
            }
            int scr = 0;
            if (cnt <= 2)
             for (int k = 0; k < m; k++)
             scr += equal(arr[a][k], s);
            mx_scr = max(mx_scr, scr);
            debug(arr[a][i], arr[a][j], s, scr);
        }
    }
    mx_scr = min(mx_scr, 26*26-1);
    cout << mx_scr << "\n";
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
