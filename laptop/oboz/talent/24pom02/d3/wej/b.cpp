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
#define asrt(x) if (!(x)) { cerr << "Check failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
#define asrt(x)
#endif
#define pii pair<int,int>
#define inf 1'000'000'000
#define llinf 8'000'000'000'000'000'000
#define mod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define eps 0.00000000001
#define all(x) x.begin(),x.end()
#define decrease(x) x,vector<x>,greater<x>
#define maxn 20
typedef long long ll;
typedef long double ld;

int dist[maxn + 5][maxn + 5];

void floyd_warshal(int n) {
    for (int k = 1; k <= n; k++)
     for (int i = 1; i <= n; i++)
     for (int j = 1; j <= n; j++)
     dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
}

void solve() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++)
     for (int j = 1; j <= n; j++)
     if (i != j)
     dist[i][j] = inf;
    for (int i = 1; i < n; i++) {
        int a, b;
        cin >> a >> b;
        dist[a][b] = 1;
        dist[b][a] = 1;
    }
    floyd_warshal(n);
    vector <int> perm;
    for (int i = 1; i <= n; i++) perm.push_back(i);
    int mn = inf, mx = 0;
    do {
        int cost = 0;
        bool valid = true;
        for (int i = 0; i < n; i++) {
            if (perm[i] == i + 1) {
                valid = false;
                break;
            }
            cost += dist[i + 1][perm[i]];
        }
        if (!valid) continue;
        mn = min(mn, cost);
        mx = max(mx, cost);
        // debug(perm, cost, mn, mx);
    } while (next_permutation(all(perm)));
    cout << mn << " " << mx << "\n";
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    int t = 1;
    //scanf("%d", &t);
    while (t--) solve();
}