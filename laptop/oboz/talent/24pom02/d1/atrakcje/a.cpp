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
#define maxn 20'000
#define maxk 20
typedef long long ll;
typedef long double ld;

int requierments[maxk + 5];
unordered_map <int, int> dp;
int dist[maxk + 5][maxk + 5];

inline int conv(int a, int b) {
    return (a << 8) + b;
}

inline void prop_dp(int mask, int v, int k) {
    for (int i = 0; i < k; i++)
     if (((1 << i) & mask) == 0)
     if ((requierments[i] & mask) == requierments[i]) {
        int new_mask = conv(mask | (1 << i), i);
        int new_val = dp[conv(mask, v)] + dist[v][i];
        if (dp[new_mask]) dp[new_mask] = min(dp[new_mask], new_val);
        else dp[new_mask] = new_val;
    }
    debug(mask, v, dp[conv(mask, v)]);
    if (mask != (1 << k) - 1) dp.erase(conv(mask, v));
}

vector <pii> g[maxn + 5];
bool visited[maxn + 5];
int dist2[maxn + 5];
inline void dijkstra(int x) {
    priority_queue <decrease(pii)> pq;
    pq.push({0, x});
    while (!pq.empty()) {
        auto [d, v] = pq.top();
        pq.pop();
        if (!visited[v]) {
            visited[v] = true;
            dist2[v] = d;
            for (auto [i, c]: g[v])
             if (!visited[i])
             pq.push({d + c, i});
        }
    }
}

inline void solve() {
    int n, m, k;
    cin >> n >> m >> k;
    while (m--) {
        static int a, b, c;
        cin >> a >> b >> c;
        g[a].push_back({b, c});
        g[b].push_back({a, c});
    }
    if (k == 0) {
        dijkstra(1);
        cout << dist2[n] << "\n";
        return;
    }
    int req;
    cin >> req;
    while (req--) {
        static int r, s;
        cin >> r >> s;
        s -= 2; r -= 2;
        requierments[s] |= (1 << r);
    }
    for (int i = 2; i <= k + 1; i++) {
        dijkstra(i);
        for (int j = 0; j < k; j++) dist[i - 2][j] = dist2[j + 2];
        for (int j = 1; j <= n; j++) visited[j] = false;
    }
    // for (int i = 0; i < (1 << k); i++) 
    //  for (int j = 0; j < k; j++)
    //  dp[i][j] = inf;
    dijkstra(1);
    for (int i = 1; i <= n; i++) visited[i] = false;
    for (int i = 0; i < k; i++) {
        if (requierments[i] == 0)
         dp[conv(1 << i, i)] = dist2[i + 2];
        // debug(requierments[i], dp[1 << i][i]);
    }
    for (int i = 0; i < (1 << k); i++) 
     for (int j = 0; j < k; j++)
     if (dp[conv(i, j)])
     prop_dp(i, j, k);
    dijkstra(n);
    int scr = inf;
    for (int i = 0; i < k; i++)
     if (dp[conv((1 << k) - 1, i)]) {
        debug(dp[conv((1 << k) - 1, i)], dist2[i + 2]);
        scr = min(scr, dp[conv((1 << k) - 1, i)] + dist2[i + 2]);
    }
    cout << scr << "\n";
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //scanf("%d", &t);
    while (t--) solve();
}
