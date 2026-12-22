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
#define maxn 1'000'000
typedef long long ll;
typedef long double ld;

int n, m;
vector <vector <bool> > usable;
int axis_usable[maxn + 5];

vector <pii> neighbours = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};
void check_if_usable(int i, int j) {
    if (!usable[i][j] || (i == 1 && j == 1) || (i == n && j == m)) return;
    int cnt1 = 0;
    for (int k: {0, 1}) cnt1 += !usable[i + neighbours[k].first][j + neighbours[k].second];
    int cnt2 = 0;
    for (int k: {2, 3}) cnt2 += !usable[i + neighbours[k].first][j + neighbours[k].second];
    if (cnt1 == 2 || cnt2 == 2) {
        debug(i, j, cnt1, cnt2);
        axis_usable[i + j]--;
        usable[i][j] = false;
        for (auto [di, dj]: neighbours) check_if_usable(i + di, j + dj);
    }
}

void grow(int i, int j) {
    if (!usable[i][j]) return;
    usable[i][j] = false;
    axis_usable[i + j]--;
    for (auto [di, dj]: neighbours) check_if_usable(i + di, j + dj);
}

void solve() {
    cin >> n >> m;
    usable.resize(n + 2, vector<bool>(m + 2, false));
    for (int i = 1; i <= n; i++)
     for (int j = 1; j <= m; j++) {
        axis_usable[i + j]++;
        usable[i][j] = true;
    }
    for (int i = 1; i <= n; i++)
     for (int j = 1; j <= m; j++) {
        int x;
        cin >> x;
        if (x) grow(i, j);
    }
    debug(usable);
    for (int i = 1; i <= n + m; i++) debug(i, axis_usable[i]);
    int q;
    cin >> q;
    while (q--) {
        int i, j;
        cin >> i >> j;
        debug(i, j, row_usable[i], column_usable[j], axis_usable[i + j], usable[i][j]);
        if (!usable[i][j]) cout << "1\n";
        else if (axis_usable[i + j] == 1) cout << "0\n";
        else {
            grow(i, j);
            cout << "1\n";
        }
        asrt(usable[1][1]);
        asrt(usable[n][m]);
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
