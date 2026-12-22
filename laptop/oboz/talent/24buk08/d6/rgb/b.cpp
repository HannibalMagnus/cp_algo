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
#define maxw 50
typedef long long ll;
typedef long double ld;

bool dp[maxw + 5][maxw + 5][10];

vector <pair <char, char> > conv_dict = {{'r', 'w'}, {'g', 'r'}, {'b', 'r'}, {'g', 'w'}, {'b', 'w'}, {'b', 'g'}};
int conv(char c1, char c2) {
    if (c1 == c2) return 0;
    if (c1 > c2) swap(c1, c2);
    pair <char, char> c = {c1, c2};
    for (int i = 0; i < (int)conv_dict.size(); i++)
     if (conv_dict[i] == c)
     return i + 1;
    cerr << c;
    asrt("Pattern not found"[0] == 0);
    return -1;
}

void solve() {
    int h, w;
    cin >> h >> w;
    for (int _h = 0; _h < h; _h++) {
        string s;
        cin >> s;
        for (int i = 0; i < w; i++)
         for (int j = i + 1; j < w; j++) {
            int ind = conv(s[i], s[j]);
            dp[i][j][ind] = true;
            if (dp[i][j][7 - ind]) {
                cout << "possible\n";
                return;
            }
        }
    }
    cout << "impossible\n";
}

signed main() {
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
