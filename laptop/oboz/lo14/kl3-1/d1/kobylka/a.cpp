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
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
#endif
#ifdef LOCAL
#define asrt(x) if (!(x)) { cerr << "Assertion failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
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
#define maxn 1'500
#define maxa 1'000'000
typedef long long ll;
typedef long double ld;

vector <int> temp(4);

template <int base>
class Tree {
    int T[base];
    int mx[5];
    public:
    Tree() {
        for (int i = 0; i < base; i++) T[i] = -inf;
        mx[0] = mx[1] = mx[2] = mx[3] = mx[4] = -inf;
    }
    inline void update(int x, int val) {
        for (int i = 0; i < 4; i++) 
         if (mx[i] < val) {
            for (int j = 3; j > i; j--) mx[j] = mx[j - 1];
            mx[i] = val;
            break;
        }
        T[x] = val;
    }
    inline int query(int x) {
        for (int i = x; i < x + 3; i++) temp[i-x] = T[i];ll
        sort(all(temp), greater<int>());
        for (int i = 0; i < 4; i++)
         if (mx[i] != temp[i])
         return mx[i];
        asrt(false);
        return -inf;
    }
};

int n, start_i, start_j;
Tree <1 << 11> vertical[maxn + 5];
Tree <1 << 11> horizontal[maxn + 5];

inline int get_node_value(int i, int j) {
    if (i == start_i && j == start_j) return 1;
    return 1 + max({
        horizontal[i - 1].query(j - 1),
        horizontal[i + 1].query(j - 1),
        vertical[j - 1].query(i - 1),
        vertical[j + 1].query(i - 1)
    });
}

inline int add_same_value_nodes(vector <pii> nodes) {
    int mx = -inf;
    vector <int> values;
    for (auto [i, j]: nodes) values.push_back(get_node_value(i, j));
    debug(nodes);
    debug(values);
    for (int k = 0; k < (int)nodes.size(); k++) {
        mx = max(mx, values[k]);
        auto [i, j] = nodes[k];
        horizontal[i].update(j, values[k]);
        vertical[j].update(i, values[k]);
    }
    return mx;
}

vector <tuple <int, int, int> > nodes;
// vector <pii> nodes[maxa + 5];

inline void solve() {
    int mx_a = 0;
    cin >> n >> start_j >> start_i;
    for (int i = 1; i <= n; i++)
     for (int j = 1; j <= n; j++) {
        static int x;
        cin >> x;
        // nodes[x].push_back({i, j});
        nodes.push_back({x, i, j});
        mx_a = max(mx_a, x);
    }
    sort(all(nodes));
    int prev_val = -inf;
    int mx = -inf;
    vector <pii> same_nodes;
    for (auto [x, i, j]: nodes) {
        if (x == prev_val) same_nodes.push_back({i, j});
        else {
            debug(prev_val);
            mx = max(mx, add_same_value_nodes(same_nodes));
            same_nodes.clear();
            same_nodes.push_back({i, j});
            prev_val = x;
            #ifdef DEBUG
            cerr << "\n";
            #endif
        }
    }
    mx = max(mx, add_same_value_nodes(same_nodes));
    // int mx = -inf;
    // for (int i = 1; i <= mx_a; i++) mx = max(mx, add_same_value_nodes(nodes[i]));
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
