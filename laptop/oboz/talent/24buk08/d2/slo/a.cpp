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
#define bits(x) ((x==0)?0:32-__builtin_clz(x))
#define arrsize(x) (sizeof(x)/sizeof(x[0]))
#define maxn 500
typedef long long ll;
typedef long double ld;

template <int n>
class Flow {
    vector <int> weights;
    vector <tuple <int, int, int> > edges;
    vector <pii> g[n + 5];
    vector <tuple <int, int, int> > pending_minimal;
    int cnt = 0, scr = 0, phantom_edges = 0;

    void flip(int x, int val) {
        weights[x ^ 1] += val;
        weights[x] -= val;
    }

    bool visited[n + 5];
    void clear_vis() {for (int i = 0; i < arrsize(visited); i++) {visited[i] = false;}}
    int dfs(int v, int water = inf) {
        if (v == estuary) return water;
        visited[v] = true;
        for (auto [i, c]: g[v])
         if (!visited[i]) {
            int mx_water = dfs(i, min(water, weights[c]));
            if (mx_water) {
                flip(c, mx_water);
                return mx_water;
            }
        }
        return 0;
    }
    
    void remove_last_edge() {
        g[get<0>(edges.back())].pop_back();
        weights.pop_back();
        edges.pop_back();
    }

    public:
    
    int source = 0, estuary = 1;

    void append(int a, int b, int l, int r) {
        g[a].push_back({b, cnt++});
        weights.push_back(r - l);
        g[b].push_back({a, cnt++});
        weights.push_back(0);
        edges.push_back({a, b, r - l});
        if (l > 0) pending_minimal.push_back({a, b, l});
    }

    void initiate_minimal(int phantom_source, int phantom_estuary) {
        int l_sum = 0;
        for (auto [a, b, l]: pending_minimal) {
            append(phantom_source, b, 0, l);
            append(a, phantom_estuary, 0, l);
            l_sum += l;
        }
        append(estuary, source, 0, l_sum);
        phantom_edges = 2 * pending_minimal.size() + 1;
        pending_minimal.clear();
    }

    int make_flow() {
        int increase = dfs(source);
        while (increase > 0) {
            scr += increase;
            increase = dfs(source);
        }
        return scr;
    }

    int lower_bound_flow() {
        int old_source = source, old_estuary = estuary;
        initiate_minimal(n + 1, n + 2);
        source = n + 1;
        estuary = n + 2;
        make_flow();
        source = old_source;
        estuary = old_estuary;
        for (int i = 0; i < 2 * phantom_edges; i++) remove_last_edge();
        make_flow();
        return scr;
    }

    vector <tuple <int, int, int> > retrieve() {
        vector <tuple <int, int, int> > res;
        for (int i = 0; i < (int)edges.size(); i++) {
            auto [a, b, c] = edges[i];
            if (weights[2 * i] != c)
             res.push_back({a, b, c - weights[2 * i]});
        }
        return res;
    }
};

Flow <maxn + 30> flow;
bool banned[maxn + 5][30];
char green[maxn + 5];
int mn[30];
int mx[30];
vector <int> tmp(30);

void solve() {
    for (int i = 0; i < 30; i++) {
        mn[i] = 0;
        mx[i] = inf;
    }
    int q, n;
    cin >> q >> n;
    for (int i = 0; i < n; i++) green[i] = 0;
    for (int i = 1; i < q; i++) {
        string a, b;
        cin >> a >> b;
        for (int j = 0; j < 30; j++) tmp[j] = 0;
        for (int j = 0; j < n; j++) {
            int letter = a[j] - 'a' + 1;
            if (b[j] == 'G') green[j] = letter;
            if (b[j] == 'Y' || b[j] == 'B') banned[j][letter] = true;;
            if (b[j] == 'G' || b[j] == 'Y') tmp[letter]++;
            else tmp[letter] += n + 1;
        }
        for (int j = 0; j < 30; j++) {
            if (tmp[j] > n) mx[j] = mn[j] = tmp[j] % (n + 1);
            else mn[j] = max(mn[j], tmp[j]);
        }
    }
    flow.source = 0;
    for (int i = 1; i <= 26; i++)
     flow.append(0, i, mn[i], mx[i]);
    for (int i = 0; i < n; i++) {
        if (green[i]) flow.append(green[i], 27 + i, 0, 1);
        else for (int j = 1; j <= 26; j++) 
         if (!banned[i][j])
         flow.append(j, 27 + i, 0, 1);
        flow.append(27 + i, 27 + n, 0, 1);
    }
    flow.estuary = 27 + n;
    flow.lower_bound_flow();
    auto v = flow.retrieve();
    string res;
    res.resize(n);
    for (auto [a, b, c]: v) 
     if (1 <= a && a <= 26)
     res[b - 27] = a + 'a' - 1;
    cout << res << "\n";
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
