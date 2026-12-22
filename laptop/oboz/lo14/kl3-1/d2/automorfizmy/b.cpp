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
#define maxn 200'000
typedef long long ll;
typedef long double ld;

int p[maxn + 5];

//converts a bitmask to a vector
vector <bool> convert(ll mask, int m) {
    vector <bool> res(m);
    for (int i = 0; i < m; i++)
     res[i] = (mask >> i) & 1;
    return res;
}

//covnerts to vertices into one ID | for(i)for(j>i)print(convert(i,j,n)) should print arithmetic sequence 
int convert(int i, int j, int n) {
    return (n - 1) * n / 2 - (n - i) * (n - i + 1) / 2 + (j - i);
}

//checks if a graph given by a mask is good
bool good(ll mask, int n, int m) {
    auto edges = convert(mask, m);
    for (int i = 1; i < n; i++)
     for (int j = i + 1; j <= n; j++)
     if (edges[convert(i, j, n)] != (edges[convert(min(p[i], p[j]), max(p[i], p[j]), n)] ^ (p[i] > p[j]))) //convert takes i<j, so for p[i]>p[j] reverse is needed
     return false;
    #ifdef DEBUG
    debug(edges);
    #endif
    return true;
}

void solve() {
    int n;
    cin >> n;
    ll m = n * (n - 1) / 2;
    for (int i = 1; i <= n; i++) cin >> p[i];
    #ifdef DEBUG
    vector <int> ver_i, ver_j;
    for (int i = 1; i < n; i++)
     for (int j = i + 1; j <= n; j++) {
        ver_i.push_back(i);
        ver_j.push_back(j);
    }
    debug(ver_i);
    debug(ver_j);
    #endif
    int cnt = 0;
    for (ll mask = 0; mask < (1ll << m); mask++)
     cnt += good(mask, n, m);
    #ifdef DEBUG
    cerr << cnt << "\n";
    #endif
    cout << cnt % 1000 << "\n";
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
