#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <cmath>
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
template<class T>
auto operator<<(ostream& o, const T& x) -> decltype(x.end(), o) {
    o << '{';
    int i = 0;
    for (const auto& e : x) {
        o << (", ") + 2 * !i++ << e;
    }
    return o << '}';
}
//#define DEBUG
#ifdef DEBUG
#define fastio()
#define debug(x...) cerr << "[" #x "]: ", [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << '\n'
#define asrt(x) if (!(x)) { cerr << "Check failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
#define asrt(x)
#endif
#define pii pair<int,int>
#define inf 2'000'000'000
#define llinf 8'000'000'000'000'000'000
#define mod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define eps 0.00000000001
#define all(x) x.begin(),x.end()
#define maxn 1'000
typedef long long ll;
typedef long double ld;

ld dist(pair <ld, ld> pos1, pair <ld, ld> pos2) {
    auto [x1, y1] = pos1;
    auto [x2, y2] = pos2;
    ld dx = x2 - x1;
    ld dy = y2 - y1;
    return sqrtl(dx * dx + dy * dy);
}

ld solve2(vector <pii> v1, vector <pii> v2) {
    ld scr = 0;
    vector <tuple <ld, int, int> > edges;
    vector <bool> was1(v1.size());
    vector <bool> was2(v2.size());
    for (int i = 0; i < (int)v1.size(); i++)
     for (int j = 0; j < (int)v2.size(); j++)
     edges.push_back({dist(v1[i], v2[j]), i, j});
    sort(all(edges));
    for (auto [dist, i, j]: edges)
     if (!was1[i] && !was2[j]) {
        scr += dist;
        was1[i] = was2[j] = true;
    }
    return scr;
}

vector <pii> magistri;
vector <pii> discipuli;
vector <pii> placentae_compressae;

void solve() {
    int n, m, l;
    scanf("%d%d%d", &n, &m, &l);
    for (int i = 0; i < n; i++) {
        int a, b;
        scanf("%d%d", &a, &b);
        magistri.push_back({a, b});
    }
    for (int i = 0; i < m; i++) {
        int a, b;
        scanf("%d%d", &a, &b);
        discipuli.push_back({a, b});
    }
    for (int i = 0; i < l; i++) {
        int a, b;
        scanf("%d%d", &a, &b);
        placentae_compressae.push_back({a, b});
    }
    ld res;
    res = solve2(magistri, discipuli) + solve2(magistri, placentae_compressae);
    printf("%Lf\n", res);
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //scanf("%d", &t);
    while (t--) solve();
}
