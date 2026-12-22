#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <map>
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
#define asrt(x) if (!(x)) { cerr << "Assertion failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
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
#define maxn 100'000
typedef long long ll;
typedef long double ld;

template <int base>
class Tree {
    vector <pii> T[base << 1];
    vector <pii> events;
    void dfs(int v) {
        for (auto x: T[v]) events.push_back(x);
        if (v < base) {
            dfs(2 * v);
            dfs(2 * v + 1);
        }
        for (auto x: T[v]) events.push_back({-1, x.first});
    }
    public:
    void update(int l, int r, pii x) {
        l += base;
        r += base;
        while (l <= r) {
            if (l % 2 == 1) T[l].push_back(x);
            if (r % 2 == 0) T[r].push_back(x);
            l = (l + 1) / 2;
            r = (r - 1) / 2;
        }
    }
    vector <pii> query() {
        dfs(1);
        return events;
    }
};

int unifind[maxn + 5];
int uf_size[maxn + 5];
vector <int> unifind_evetns;
int find(int x) {return (unifind[x] == x)? x : unifind[x];}
void uni(int a, int b) {
    a = find(a);
    b = find(b);
    if (uf_size[a] < uf_size[b]) swap(a, b);
    unifind[b] = a;
    unifind_evetns.push_back(b);
}
void undo() {
    int a = unifind_evetns.back();
    uf_size[find(a)] -= uf_size[a];
    unifind[a] = a;
}
void generate(int n) {
    for (int i = 0 ; i <= n; i++) {
        unifind[i] = i;
        uf_size[i] = 1;
    }
}

tuple <int, int, int, int> edges[maxn + 5];

map <ll, bool> cost_exist;
priority_queue <pair <int, int> > current_edges;
int start_time[maxn + 5];
Tree <1 << 20> T;

void solve() {
    int n, m, x, y, k;
    cin >> n >> m >> x >> y >> k;
    generate(n);
    for (int i = 1; i <= m; i++) {
        int a, b, c, d;
        cin >> a >> b >> c >> d;
        edges[i] = {c, d, a, b};
        cost_exist[c] = true;
    }
    cost_exist[inf] = true;
    sort(edges + 1, edges + m + 1);
    int time = 0;
    int ind = 1;
    current_edges.push({-inf, -inf});
    for (auto [c, dum]: cost_exist) {
        time++;
        ll max_d = ((ll)k - c * x) / y;
        while (get<0>(edges[ind]) <= c) {
            auto [c2, d, a, b] = edges[ind];
            if (d <= max_d) {
                start_time[ind] = time;
                current_edges.push({d, ind});
            }
            ind++;
        }
        while (current_edges.top().first > max_d) {
            int v = current_edges.top().second;
            current_edges.pop();
            auto [c2, d, a, b] = edges[v];
            T.update(start_time[v], time, pii(a, b));
        }
    }
    int mx = 1;
    auto events = T.query();
    for (auto [a, b]: events) {
        if (a == -1) undo();
        uni(a, b);
        mx = max(mx, uf_size[find(a)]);
    }
    cout << mx << "\n";
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
