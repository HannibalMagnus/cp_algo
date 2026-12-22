#include <iostream>
#include <chrono>
#include <algorithm>
#include <vector>
#include <numeric>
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
#define maxn 1500
typedef long long ll;
typedef long double ld;

int random(int a, int b) {return rand() % (b - a + 1) + a;}

map <tuple <int, int, int>, bool> query_map;

bool query(int a, int b, int c) {
    if (a == b) return false;
    if (a > b) swap(a, b);
    if (query_map.find({a, b, c}) != query_map.end()) return query_map[{a, b, c}];
    if (query_map.find({min(a, c), max(a, c), b}) != query_map.end())
     if (query_map[{min(a, c), max(a, c), b}])
     return false;
    if (query_map.find({min(b, c), max(b, c), a}) != query_map.end())
     if (query_map[{min(b, c), max(b, c), a}])
     return false;
    cout << "? " << a << " " << c << " " << b << "\n" << flush;
    string s;
    cin >> s;
    return query_map[{a, b, c}] = (s == "Yes");
}

int path_length(int a, int b, int n, vector <int> vset) {
    if (vset.size() == 0) {
        vset.resize(n);
        iota(all(vset), 1);
    }
    int cnt = 0;
    for (int i: vset)
     if (i != a && i != b)
     cnt += query(a, b, i);
    return cnt;
}

vector <int> path(int a, int b, int n) {
    vector <int> cnt;
    for (int i = 1; i <= n; i++)
     if (i != a && i != b)
     if(query(a, b, i))
     cnt.push_back(i);
    return cnt;
}

pii find_leafs(int depth, int n) {
    while (true) {
        int a = random(1, n), b = random(1, n);
        if (a == b) continue;
        int l = path_length(a, b, n, {});
        debug(a, b, l);
        if (l == 2 * depth - 1)
         return {a, b};
    }
}

bool used[maxn + 5];

void solve() {
    srand(chrono::high_resolution_clock::now().time_since_epoch().count());
    int n, k;
    cin >> n >> k;
    int depth = 0;
    int temp = 1;
    while (temp < n) {
        temp = temp * k + 1;
        depth++;
    }
    debug(depth);
    auto [a, b] = find_leafs(depth, n);
    vector <int> v = path(a, b, n);
    if (v.size() == 1) {
        cout << "! " << v[0] << "\n" << flush;
        return;
    }
    vector <tuple <int, int, int>> v2;
    for (int i: v)
     for (int j: v)
     if (i != j)
     v2.push_back({path_length(i, j, n, v), i, j});
    sort(all(v2), greater<tuple <int, int, int> >());
    for (auto [l, x, y]: v2) {
        if (used[x] || used[y]) continue;
        if (l == 1) {
            int res = path(x, y, n)[0];
            cout << "! " << res << "\n" << flush;
            return;
        }
        used[x] = used[y] = true;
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
