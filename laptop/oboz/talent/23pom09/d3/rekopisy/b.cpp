#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <assert.h>
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/trie_policy.hpp>
//using namespace __gnu_pbds
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/trie_policy.hpp>

using namespace __gnu_pbds;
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
#define mod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define all(x) x.begin(),x.end()
#define maxn 100
#define maxm 34
typedef long long ll;

vector <pair <int, int> > archives[maxm];

int cost(int bitmask, int n, int m) {
    vector <int> costs(n + 1, inf);
    for (int i = 0; i < m; i++)
     if (((1 << i) & bitmask) != 0)
     for (auto j: archives[i + 1])
     costs[j.first] = min(costs[j.first], j.second);
    int scr = 0;
    for (int i = 1; i <= n; i++) {
        if (costs[i] == inf) return inf;
        scr += costs[i];
    }
    return scr;
}

vector <int> make_bitmasks(int m, int k) {
    if (m < k) return {};
    if (m == 1) {
        if (k == 0) return {0};
        else return {1};
    }
    vector <int> res;
    vector <int> temp = make_bitmasks(m - 1, k);
    for (int i: temp)
     res.push_back(i << 1);
    if (k > 0) {
        temp = make_bitmasks(m - 1, k - 1);
        for (int i: temp)
         res.push_back((i << 1) + 1);
    }
    return res;
}

void solve() {
    int n, m, k;
    scanf("%d%d%d", &n, &m, &k);
    for (int i = 1; i <= n; i++) {
        int a, b;
        scanf("%d%d", &a, &b);
        archives[a].push_back({i, b});
        scanf("%d%d", &a, &b);
        archives[a].push_back({i, b});
    }
    int scr = inf;
    for (int i = 0; i < (1 << m); i++)
     if (__builtin_popcount(i) == k)
     scr = min(scr, cost(i, n, m));
    // vector <int> bitmasks = make_bitmasks(m, k);
    // for (int i: bitmasks)
    //  scr = min(scr, cost(i, n, m));
    if (scr == inf)
     printf("-1\n");
    else
     printf("%d\n", scr);
}

signed main() {
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    int t = 1;
    while (t--) solve();
}
