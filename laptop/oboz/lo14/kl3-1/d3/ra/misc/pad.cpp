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
#define maxn
typedef long long ll;
typedef long double ld;

int key[] = {95, 219, 242, 110, 96, 129, 47, 243, 98, 99, 83, 124, 91, 60, 23, 17, 42, 193, 151, 101, 154, 12, 197, 192, 145, 146, 233, 36, 177, 1, 78, 248, 9, 178, 142, 16, 224, 33, 184, 221, 232, 138, 239, 215, 78, 90, 11, 234, 152, 15, 164, 133, 167, 71, 182, 250, 114, 119, 173, 140, 164, 156, 45, 150, 193, 81, 116, 123, 49, 195, 33, 217, 190, 178, 156, 51, 111, 14, 248, 125, 170, 98, 218};
int cipher[] = {11, 186, 159, 78, 7, 229, 85, 154, 7, 67, 32, 29, 123, 83, 112, 125, 69, 178, 237, 0, 244, 101, 164, 236, 177, 243, 133, 65, 145, 111, 39, 157, 41, 198, 235, 48, 171, 64, 202, 178, 132, 235, 207, 255, 62, 63, 124, 132, 241, 106, 132, 230, 207, 40, 210, 128, 27, 87, 194, 172, 198, 233, 73, 239, 175, 52, 31, 91, 117, 234, 13, 249, 213, 221, 248, 19, 28, 116, 151, 14, 222, 27, 244};

void solve() {
    int n = arrsize(key);
    for (int i = 0; i < n; i++) cout << (char)(key[i] ^ cipher[i]);
    cout << '\n';
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
