#include <iostream>
#include <unordered_set>
#include <algorithm>
#include <vector>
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
#define ntmod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define eps 0.00000000001
#define all(x) x.begin(),x.end()
#define rev(x) x.rbegin(),x.rend()
#define decrease(x) x,vector<x>,greater<x>
#define bits(x) ((x==0)?0:32-__builtin_clz(x))
#define arrsize(x) (sizeof(x)/sizeof(x[0]))
#define maxn 1'000
#define maxq 300'000
#define int long long
typedef long long ll;
typedef long double ld;
inline int popcount(int x) {
    static int scr;
    scr = 0;
    while (x > 0) {
        scr += x & 1;
        x >>= 1;
    }
    return scr;
}

string arr[maxn + 5];
char get_arr(int i, int j) {return (i < 0 || j < 0)? '#' : arr[i][j];}

// int mx_column[maxn + 5][maxn + 5];
// void make_mx_column(int n) {
//     for (int i = 1; i <= n; i++)
//      for (int j = 0; j < n; j++)
//      mx_column[i][j] = (arr[i][j] == '.')? mx_column[i - 1][j] + 1 : 0;
// }

namespace { // max anchored
    int mx_anchored1[maxn + 5][maxn + 5];
    void anchor_squares1(int n) {
        // vector <pii> v;
        // v = {0, -1};
        // for (int )
        for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            if (i * j == 0) mx_anchored1[i][j] = arr[i][j] == '.';
            else if (arr[i][j] == '.') {
                mx_anchored1[i][j] = min({mx_anchored1[i-1][j], mx_anchored1[i][j-1], mx_anchored1[i - 1][j - 1]}) + 1;
            }
        }
    }

    int mx_anchored2[maxn + 5][maxn + 5];
    void anchor_squares2(int n) {
        // vector <pii> v;
        // v = {0, -1};
        // for (int )
        for (int i = 0; i < n; i++)
        for (int j = n-1; j >= 0; j--) {
            if (i * j == 0) mx_anchored2[i][j] = arr[i][j] == '.';
            else if (arr[i][j] == '.') {
                mx_anchored2[i][j] = min({mx_anchored2[i-1][j], mx_anchored2[i][j+1], mx_anchored2[i - 1][j + 1]}) + 1;
            }
        }
    }

    int mx_anchored3[maxn + 5][maxn + 5];
    void anchor_squares3(int n) {
        // vector <pii> v;
        // v = {0, -1};
        // for (int )
        for (int i = n-1; i >= 0; i--)
        for (int j = 0; j < n; j++) {
            if (i * j == 0) mx_anchored3[i][j] = arr[i][j] == '.';
            else if (arr[i][j] == '.') {
                mx_anchored3[i][j] = min({mx_anchored3[i+1][j], mx_anchored3[i][j-1], mx_anchored3[i + 1][j - 1]}) + 1;
            }
        }
    }

    int mx_anchored4[maxn + 5][maxn + 5];
    void anchor_squares4(int n) {
        // vector <pii> v;
        // v = {0, -1};
        // for (int )
        for (int i = n - 1; i >= 0; i--)
        for (int j = n - 1; j >= 0; j--) {
            if (i * j == 0) mx_anchored4[i][j] = arr[i][j] == '.';
            else if (arr[i][j] == '.') {
                mx_anchored4[i][j] = min({mx_anchored4[i+1][j], mx_anchored4[i][j+1], mx_anchored4[i + 1][j + 1]}) + 1;
            }
        }
    }
    void anchor(int n) {
        anchor_squares1(n);
        anchor_squares2(n);
        anchor_squares3(n);
        anchor_squares4(n);
    }
}

int center[maxn + 5][maxn + 5];

vector <tuple <int, int, int> > edges;

int ans[maxq + 5];

int n;
int conv(int i, int j) {return i * n + j;}

int unifind[maxn * (maxn + 5)];
unordered_set <int> queries[maxn * (maxn + 5)];
int find(int x) {return (unifind[x] == x)? x : unifind[x] = find(unifind[x]);}
vector <int> uni(int a, int b) {
    a = find(a);
    b = find(b);
    vector <int> res;
    if (a != b) {
        if (queries[a].size() < queries[b].size()) swap(a, b);
        debug(green, a, b);
        debug(yellow, queries[a]);
        debug(yellow, queries[b]);
        for (int i: queries[b]) {
            if (queries[a].contains(i)) {
                queries[a].erase(i);
                res.push_back(i);
            } else {
                queries[a].insert(i);
            }
        }
        unifind[b] = a;
    }
    return res;
}

inline void solve() {
    cin >> n;
    for (int i = 0; i < n; i++) cin >> arr[i];
    anchor(n);
    for (int i = 0; i < n; i++)
     for (int j = 0; j < n; j++) {
        center[i][j] = min({mx_anchored1[i][j], mx_anchored2[i][j], mx_anchored3[i][j], mx_anchored4[i][j]});
        if (i) edges.push_back({-min(center[i][j], center[i - 1][j]), conv(i, j), conv(i - 1, j)});
        if (j) edges.push_back({-min(center[i][j], center[i][j - 1]), conv(i, j), conv(i, j - 1)});
    }
    sort(all(edges));

    // cout << blue;
    // for (int i = 0; i < n; i++) {
    //     for (int j = 0; j < n; j++) cout << center[i][j] << " ";
    //     cout << "\n";
    // }
    // cout << reset;

    debug(violet, edges);

    int q;
    cin >> q;
    for (int i = 1; i <= q; i++) {
        int a, b, c, d;
        cin >> a >> b >> c >> d;
        queries[conv(a - 1, b - 1)].insert(i);
        queries[conv(c - 1, d - 1)].insert(i);
    }

    for (int i = 0; i < n; i++)
     for (int j = 0; j < n; j++)
     debug(orange, i, j, conv(i, j));

    for (int i = 0; i <= n * n; i++) unifind[i] = i;
    for (auto [d, i, j]: edges) {
        debug(cyan, d, i, j);
        if (d == 0) break;
        auto v = uni(i, j);
        for (int k: v) ans[k] = (-d) * 2 - 1;
    }

    for (int i = 1; i <= q; i++) cout << ans[i] << "\n";
}

signed main() {
    asrt(maxn + 0 != 0);
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
