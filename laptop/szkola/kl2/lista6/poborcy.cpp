#include <iostream>
#include <cmath>
#include <random>
#include <chrono>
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
#define llinf 2'000'000'000'000'000'000
#define mod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define eps 0.00000000001
#define all(x) x.begin(),x.end()
#define decrease(x) x,vector<x>,greater<x>
#define maxn 200'000
#define max_bucket 600
typedef long long ll;
typedef long double ld;

vector <pii> g[maxn + 5];
pair <int, int> parent[maxn + 5];
vector <pii> children[maxn + 5];
ll dp[maxn + 5][10];
ll dp_helper[5][2 * max_bucket + 5][2];
// ll get_dp_helper(int i, int j, int k) {return (i < 0 || j < 0 || k < 0)? -llinf: dp_helper[i][j][k];}
void pre_clear_dp_helper() {
    for (auto &i: dp_helper)
     for (auto &j: i)
     for (auto &k: j)
     k = -llinf;
}

inline void set_dp(int v) {
    if (children[v].size() == 0) {
        dp[v][0] = 0;
        dp[v][1] = parent[v].second;
        dp[v][2] = dp[v][3] = dp[v][4] = -llinf;
        return;
    }
    int bucket = min(max_bucket, (int)children[v].size() + 2);
    debug(bucket);
    for (int i: {0, 1})
     for (int j = 1; j < 2 * bucket; j++)
     for (auto k: {0, 1})
     dp_helper[i][j][k] = -llinf;
    dp_helper[0][bucket][0] = 0;
    int idx = 1;
    for (auto [i, val]: children[v]) {
        for (int j = 1; j < 2 * bucket; j++)
         for (int k: {0, 1}) {
            dp_helper[idx][j][k] = max({
                dp_helper[idx - 1][j][(k + 1) % 2] + dp[i][2],
                dp_helper[idx - 1][j - 1][k] + dp[i][1],
                dp_helper[idx - 1][j + 1][k] + dp[i][3],
                dp_helper[idx - 1][j][k] + max(dp[i][0], dp[i][4])
            });
            debug(i, j, k, dp_helper[1][j][k]);
        }
        for (int j = 1; j < 2 * bucket; j++)
         for (int k: {0, 1}) {
            dp_helper[0][j][k] = dp_helper[1][j][k];
            dp_helper[1][j][k] = -llinf;
         }
    }
    idx--;
    int father_cost = parent[v].second;
    dp[v][0] = dp_helper[idx][bucket][0];
    dp[v][1] = dp_helper[idx][bucket][0] + father_cost;
    dp[v][2] = dp_helper[idx][bucket + 1][0] + father_cost;
    dp[v][3] = dp_helper[idx][bucket][1] + father_cost;
    dp[v][4] = dp_helper[idx][bucket - 1][0] + father_cost;
}

void rootify(int v, int father = -1, int father_cost = -inf) {
    parent[v] = {father, father_cost};
    for (auto [i, cost]: g[v]) 
     if (i != father) {
        children[v].push_back({i, cost});
        rootify(i, v, cost);
    }
    random_shuffle(all(children[v]));
}

void make_dp (int v) {
    for (auto [i, cost]: children[v]) make_dp(i);
    debug(v);
    debug(children[v], parent[v]);
    set_dp(v);
    debug(dp[v][0], dp[v][1], dp[v][2], dp[v][3], dp[v][4]);
}

void solve() {
    pre_clear_dp_helper();
    int n;
    scanf("%d", &n);
    for (int i = 1; i < n; i++) {
        static int a, b, c;
        scanf("%d%d%d", &a, &b, &c);
        g[a].push_back({b, c});
        g[b].push_back({a, c});
    }
    rootify(1);
    make_dp(1);
    printf("%lld\n", dp[1][0]);
}

signed main() {
    srand(chrono::high_resolution_clock::now().time_since_epoch().count());
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //scanf("%d", &t);
    while (t--) solve();
}
