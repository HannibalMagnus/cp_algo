#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <map>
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
#define maxn 10'000
typedef long long ll;
typedef long double ld;

void solve() {
    int n;
    cin >> n;
    vector <int> v(n);
    map <int, int> scale;
    for (int i = 0; i < n; i++) {
        cin >> v[i];
        scale[v[i]] = 1;
    }
    int cnt = 1;
    for (auto &[a, b]: scale) b = cnt++;
    for (int &i: v) i = scale[i];
    debug(v);

    vector <int> sorted = v;
    sort(all(sorted));
    vector <vector <int> > positions(scale.size() + 5);
    for (int i = 0; i < n; i++) positions[sorted[i]].push_back(i);
    for (auto &u: positions) u = {rev(u)};
    for (int i = 1; i <= n; i++)
     if (positions[i].size() > 0)
     debug(i, positions[i]);

    auto dist = [&](int start, int end) {
        if (start == end) return 0;
        else if (start > end) return (start | 1) - end;
        else return end - ((start | 1) ^ 1);
    };

    int mx = 0;
    for (int i = 0; i < n; i++) {
        mx = max(mx, dist(i, positions[v[i]].back()));
        debug(mx, i, v[i], positions[v[i]].back());
        positions[v[i]].pop_back();
    }
    cout << mx << "\n";
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    cin >> t;
    while (t--) solve();
}
