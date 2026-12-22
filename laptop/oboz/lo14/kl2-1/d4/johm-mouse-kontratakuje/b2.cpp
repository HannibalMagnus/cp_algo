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
#define maxn 200'000
typedef long long ll;
typedef long double ld;

bool visited[maxn + 5][2];
int arr[maxn + 5];
int dist[maxn + 5][2];

inline int bfs(int x, int dest, int n) {
    queue <pii> q;
    visited[x][0] = true;
    q.push({x, 0});
    visited[dest][1] = true;
    q.push({dest, 1});
    while (!q.empty()) {
        auto [v, t] = q.front();
        q.pop();
        if (visited[v][t ^ 1]) return dist[v][0] + dist[v][1];
        for (int i = 1; i <= n; i++)
         if (!visited[i][t])
         if (abs(v - i) <= min(arr[v], arr[i])) {
            dist[i][t] = dist[v][t] + 1;
            visited[i][t] = true;
            q.push({i, t}); 
        }
    }
    assert(false);
    return -1;
}

inline void clear(int n) {
    for (int i = 1; i <= n; i++) {
        visited[i][0] = false;
        visited[i][1] = false;
        dist[i][0] = dist[i][1] = 0;
    }
}

inline void solve() {
    int n, a, b;
    cin >> n >> a >> b;
    for (int i = 1; i <= n; i++) cin >> arr[i];
    if (a == b) cout << "0\n";
    else cout << bfs(a, b, n) << "\n";
    clear(n);
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    cin >> t;
    while (t--) solve();
}