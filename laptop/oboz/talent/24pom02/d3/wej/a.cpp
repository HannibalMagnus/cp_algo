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
#define inf 2'000'000'000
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
int parent[maxn + 5];
vector <int> children[maxn + 5];
int subtree_size[maxn + 5];
int rootify(int v, int f = -1) {
    subtree_size[v] = 1;
    parent[v] = f;
    for (auto i: g[v])
     if (i != f) {
        children[v].push_back(i);
        subtree_size[v] += rootify(i, v);
    }
    return subtree_size[v];
}

int dp[maxn + 5][2];
void set_dp(int v) {
    if (children[v].size() == 0) {
        dp[v][0] = inf;
        dp[v][1] = 0;
        debug(v, dp[v][0], dp[v][1]);
        return;
    }
    int cost = 0;
    bool joker = false;
    int unmerged = 0;
    for (int i: children[v]) {
        set_dp(i);
        if (dp[v][0] == dp[v][1]) joker = true;
        if (dp[v][0] + 2 < dp[v][1]) cost += dp[v][0];
        else {
            cost += dp[v][1];
            unmerged++;
        }
    }
    // if ((unmerged & 1) && !joker) {
    //     dp[v][0] = cost + 2 * unmerged;
    //     dp[v][1] = dp[v][0] + 2;
    // } else {
    //     dp[v][0] = cost + 2 * unmerged;
    //     if (unmerged > 2)
    //     dp[v][1] = dp[v][0];
    // }
    dp[v][0] = cost + 2 * unmerged + 2;
    dp[v][1] = dp[v][0] + 2;
    debug(v, dp[v][0], dp[v][1]);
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
    rootify(1);
    set_dp(1);
    int mx = 0;
    for (int i = 1; i <= n; i++) mx += 2 * min(subtree_size[i], n - subtree_size[i]);
    cout << dp[1][0] << " " << mx << "\n";
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //scanf("%d", &t);
    while (t--) solve();
}
