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
#define maxn 500'000
// #define int long long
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

template <int _size>
class Tree {
    const int base = 1 << _size;
    int T[1 << (_size + 1)];
    public:
    void update(int x, int val) {
        x += base;
        T[x] = val;
        while (x > 1) {
            x >>= 1;
            T[x] = max(T[2 * x], T[2 * x + 1]);
        }
    }
    int query(int l, int r) {
        int scr = 0;
        l += base;
        r += base;
        while (l <= r) {
            scr = max({scr, T[l], T[r]});
            l = (l + 1) / 2;
            r = (r - 1) / 2;
        }
        return scr;
    }
};

bool on_path_a[maxn + 5];
bool on_path_b[maxn + 5];
vector <int> path_a;
vector <int> path_b;

bool is_a[maxn + 5];
bool is_b[maxn + 5];

int rev_p[maxn + 5];
int rev_q[maxn + 5];

void go_on_path(int x, int* perm, bool* path, bool* is, vector <int> &v) {
    int y = x;
    do {
        v.push_back(y);
        path[y] = true;
        y = perm[y];
    } while (y != x);
    while (!is[v.back()]) v.pop_back();
}

bool check(int n, bool* path, bool* is) {
    for (int i = 1; i <= n; i++)
     if (!path[i] && is[i])
     return false;
    return true;
}

vector <pii> edges;
int pos_a[maxn + 5];
void get_edges() {
    for (int i = 0; i < (int)path_a.size(); i++) pos_a[path_a[i]] = i + 1;
    for (int i = 0; i < (int)path_b.size(); i++)
     if (pos_a[path_b[i]])
     edges.push_back({pos_a[path_b[i]] - 1, i});
}

Tree <20> dp;

int set_dp(int bi, int n) {
    int val = dp.query(bi + 1, n) + 1;
    dp.update(bi, val);
    debug(cyan, bi, val);
    return val;
}

void solve() {
    int n, x;
    cin >> n >> x;
    auto read1 = [&](bool* arr) {
        for (int i = 1; i <= n; i++) cin >> arr[i];
        arr[x] = true;
    };
    auto read2 = [&](int* arr) {
        for (int i = 1; i <= n; i++) {
            static int temp;
            cin >> temp;
            arr[temp] = i;
        }
    };
    read1(is_a);
    read1(is_b);
    read2(rev_p);
    read2(rev_q);
    go_on_path(x, rev_p, on_path_a, is_a, path_a);
    go_on_path(x, rev_q, on_path_b, is_b, path_b);
    debug(green, path_a);
    debug(green, path_b);
    if (!check(n, on_path_a, is_a) || !check(n, on_path_b, is_b)) {
        cout << "prokrastynacja\n";
        return;
    }
    get_edges();
    sort(rev(edges));
    debug(yellow, edges);
    for (auto [ai, bi]: edges) set_dp(bi, n);
    int scr = path_a.size() + path_b.size() - dp.query(0, n) - 1;
    cout << scr << "\n";
}

signed main() {
    asrt(maxn + 0 != 0);
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
