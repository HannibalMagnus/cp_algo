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

const int base = 1 << 20;
class Tree {
    pii T[base << 1];
    public:
    void update(int x, int val = 0) {
        x += base;
        T[x] = {val, x - base};
        while (x > 0) {
            x >>= 1;
            T[x] = max(T[2 * x], T[2 * x + 1]);
        }
    }
    pii query(int a, int b) {
        a += base;
        b += base;
        pii scr = {-1, -1};
        while (a <= b) {
            scr = max({scr, T[a], T[b]});
            a = (a + 1) >> 1;
            b = (b - 1) >> 1;
        }
        return scr;
    }
};

int arr[maxn + 5];
Tree fixed_value_left;
Tree fixed_value_right;

int dist[maxn + 5];

void visit(int v) {
    fixed_value_left.update(v);
    fixed_value_right.update(v);
}

inline void bfs(int x, int n) {
    queue <int> q;
    q.push(x);
    visit(x);
    while (!q.empty()) {
        int v = q.front();
        debug(v);
        q.pop();
        auto get_edge_left = [&]() {
            auto [val, idx] = fixed_value_left.query(v - min(arr[v], v), v - 1);
            if (val >= v) return idx;
            return -1;
        };
        auto get_edge_right = [&]() {
            auto [val, idx] = fixed_value_right.query(v + 1, v + arr[v]);
            if (val >= n - v + 1) return idx;
            return -1;
        };
        int i = get_edge_left();
        while (i != -1) {
            q.push(i);
            visit(i);
            dist[i] = dist[v] + 1;
            i = get_edge_left();
        }
        i = get_edge_right();
        while (i != -1) {
            q.push(i);
            visit(i);
            dist[i] = dist[v] + 1;
            i = get_edge_right();
        }
    }
}

void solve() {
    debug("======================================");
    int n, a, b;
    scanf("%d%d%d", &n, &a, &b);
    for (int i = 1; i <= n; i++) {
        scanf("%d", &arr[i]);
        fixed_value_left.update(i, arr[i] + i);
        fixed_value_right.update(i, arr[i] + n - i + 1);
        // debug(arr[i]);
        // debug(arr[i] + i);
        // debug(arr[i] + n - i + 1);
    }
    bfs(a, n);
    printf("%d\n", dist[b]);
    for (int i = 1; i <= n; i++) dist[i] = 0;
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    scanf("%d", &t);
    while (t--) solve();
}
