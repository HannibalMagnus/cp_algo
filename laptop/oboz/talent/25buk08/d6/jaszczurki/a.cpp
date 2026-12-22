#include <bits/stdc++.h>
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
#define red "\x1b[38;2;255;75;75m"
#define blue "\x1b[38;2;75;75;255m"
#define green "\x1b[38;2;75;255;75m"
#define gray "\x1b[38;2;140;140;140m"
#define cyan "\x1b[38;2;75;255;255m"
#define yellow "\x1b[38;2;255;255;75m"
#define violet "\x1b[38;2;190;100;255m"
#define orange "\x1b[38;2;255;180;50m"
#define reset "\x1b[0m"
#define bold "\x1b[1m"
#define underline "\x1b[4m"
#define italic "\x1b[3m"
#define strikethrough "\x1b[9m"
#define invert "\x1b[7m"
//#define DEBUG
#ifdef DEBUG
#define fastio()
#define deb(x...) cerr << "[" #x "]: ", [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << reset << "\n"
#define debug(c, x...) cerr << "[" #x "]: " << c, [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << reset << "\n"
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define deb(...)
#define debug(...)
#endif
#ifdef LOCAL
#define asrt(x) if (!(x)) { cerr << red << bold << "Assertion failed: " << reset << italic << #x << reset << " in line " << __LINE__ << endl; exit(1); }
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
#define maxn 100'000
#define int long long
typedef long long ll;
typedef long double ld;
int popcount(int x) {
    int scr = 0;
    while (x > 0) {
        scr += x & 1;
        x >>= 1;
    }
    return scr;
}

vector <int> g[maxn + 5];

int dp[maxn + 5][4][4]; // 0 - unfed and no food | 1 - unfed and food | 2 - fed and no food | 3 - fed and food
int broken;

void dp_dfs(int v, int f, int type) {
    int sum0, sum2, mn_diff1, mn_diff3;
    sum0 = sum2 = 0;
    mn_diff1 = mn_diff3 = inf;
    for (int i: g[v])
     if (i != f) {
        dp_dfs(i, v, type);
        sum0 += dp[i][0][type];
        sum2 += dp[i][2][type];
        static int d1, d3;
        d1 = dp[i][1][type] - dp[i][0][type];
        d3 = dp[i][3][type] - dp[i][2][type];
        mn_diff1 = min(mn_diff1, d1);
        mn_diff3 = min(mn_diff3, d3);
    }
    debug(green, v, f, type, g[v]);
    debug(orange, sum0, sum2, mn_diff1, mn_diff3);
    dp[v][0][type] = min(sum2, (ll)inf);
    dp[v][1][type] = min(sum0 + 1, (ll)inf);
    dp[v][2][type] = min(sum2 + mn_diff3, (ll)inf);
    dp[v][3][type] = min(sum0 + mn_diff1 + 1, (ll)inf);;
    debug(cyan, dp[v][0][type], dp[v][1][type], dp[v][2][type], dp[v][3][type]);
    if (v == broken) {
        auto clear_rest = [&](int x) {
            for (int i: {0, 1, 2, 3})
             if (i != x)
             dp[v][i][type] = inf;
        };
        switch (type) { // 0 - unfed and no food | 1 - unfed and food | 2 - fed and no food | 3 - fed and food
            case 0:
                dp[v][2][type] = dp[v][0][type];
                clear_rest(2);
                break;
            case 1:
                dp[v][3][type] = dp[v][1][type];
                clear_rest(3);
                break;
            case 2:
                dp[v][3][type] = dp[v][1][type] = inf;
                break;
            case 3:
                dp[v][2][type] = dp[v][0][type] = inf;
        }
        debug(blue, dp[v][0][type], dp[v][1][type], dp[v][2][type], dp[v][3][type]);
    }
}

bool visited[maxn + 5];
bool on_cycle[maxn + 5];
vector <int> cycle;
int find_cycle(int v, int f = -1) {
    if (visited[v]) return v;
    visited[v] = true;
    for (int i: g[v])
     if (i != f) {
        static int x;
        x = find_cycle(i, v);
        if (x < 0) return -1;
        if (x > 0) {
            cycle.push_back(v);
            on_cycle[v] = true;
            if (x == v) return -1;
            return x;
        }
    }
    return 0;
}

void break_edge(int a, int b) {
    auto remove = [&](int x, int y) {
        for (int i = 0; i < (int)g[x].size(); i++)
         if (g[x][i] == y) {
            swap(g[x][i], g[x].back());
            g[x].pop_back();
            return;
        }
    };
    remove(a, b);
    remove(b, a);
}

void solve() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        static int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    find_cycle(1);
    debug(yellow, cycle);
    int a = cycle[0], b = cycle.back();
    break_edge(a, b);
    // debug(cyan, a, g[a]);
    // debug(cyan, b, g[b]);
    broken = b;
    for (int i: {0, 1, 2, 3}) dp_dfs(a, -1, i); // 0 - unfed and no food | 1 - unfed and food | 2 - fed and no food | 3 - fed and food
    int mn = min({dp[a][0][3], dp[a][1][1], dp[a][2][2], dp[a][3][0]});
    if (mn > n) cout << "-1\n";
    else cout << mn << "\n";
}

signed main() {
    asrt(maxn + 0 != 0);
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
