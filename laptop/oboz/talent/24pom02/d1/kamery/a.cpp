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
#define maxn 100'000
typedef long long ll;
typedef long double ld;

vector <int> g[maxn + 5];

int father[maxn + 5];
vector <int> children[maxn + 5];
void make_tree(int v, int f = -1) {
    father[v] = f;
    for (int i: g[v])
     if (i != f) {
        children[v].push_back(i);
        make_tree(i, v);
    }
}

bool lit[maxn + 5];
int dp[maxn + 5][4]; //0-nie zmienia i nie do zmiany | 1-zmienia i nie do zmiany | 2-nie zmienia i do zmiany | 3-zmienia i do zmiany
void set_dp(int v) {
    // if (children[v].size() == 0) {
    //     if (lit[v]) {
    //         dp[v][0] = inf;
    //         dp[v][1] = 1;
    //         dp[v][2] = 0;
    //         dp[v][3] = inf;
    //     } else {
    //         dp[v][0] = 0;
    //         dp[v][1] = inf;
    //         dp[v][2] = inf;
    //         dp[v][3] = 1;
    //     }
    //     return;
    // }
    int change = inf, stay = 0, change2 = inf, stay2 = 0;
    for (int i: children[v]) {
        set_dp(i);
        int new_change = min({change + dp[i][0], stay + dp[i][1], inf});
        int new_stay = min({stay + dp[i][0], change + dp[i][1], inf});
        int new_change2 = min({change2 + dp[i][2], stay2 + dp[i][3], inf});
        int new_stay2 = min({stay2 + dp[i][2], change2 + dp[i][3], inf});
        change = new_change;
        stay = new_stay;
        change2 = new_change2;
        stay2 = new_stay2;
        // debug(v, change, stay, change2, stay2, "|||", i, dp[i][0], dp[i][1], dp[i][2], dp[i][3]);
    }
    debug(v, change, stay, change2, stay2);
    if (lit[v]) {
        dp[v][0] = change;
        dp[v][1] = stay2 + 1;
        dp[v][2] = stay;
        dp[v][3] = change2 + 1;
    } else {
        dp[v][0] = stay;
        dp[v][1] = change2 + 1;
        dp[v][2] = change;
        dp[v][3] = stay2 + 1;
    }
    debug(dp[v][0], dp[v][1], dp[v][2], dp[v][3]);
}

void flip(int x) {
    lit[x] ^= 1;
    for (int i: g[x]) lit[i] ^= 1;
}

bool check(int bitmask, int n) {
    for (int i = 0; i < n; i++)
     if ((1 << i) & bitmask)
     flip(i + 1);
    bool b = false;
    for (int i = 1; i <= n; i++) b |= lit[i];
    for (int i = 0; i < n; i++)
     if ((1 << i) & bitmask)
     flip(i + 1);
    return !b;
}

void solve() {
    int n;
    cin >> n;
    for (int i = 1; i < n; i++) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    for (int i = 1; i <= n; i++) cin >> lit[i];
    if (n <= 20) {
        int scr = inf;
        for (int i = 0; i < (1 << n); i++)
        if (check(i, n))
        scr = min(scr, __builtin_popcount(i));
        if (scr > n) cout << "impossible\n";
        else cout << scr << "\n";
        return;
    }
    make_tree(1);
    set_dp(1);
    int scr = min(dp[1][0], dp[1][1]);
    if (scr > n) cout << "impossible\n";
    else cout << scr << "\n";
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //scanf("%d", &t);
    while (t--) solve();
}
