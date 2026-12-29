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
typedef tuple <int, int, int, int> tii;
int popcount(int x) {
    int scr = 0;
    while (x > 0) {
        scr += x & 1;
        x >>= 1;
    }
    return scr;
}

template <int _size, int bucket_size>
class sqrt_sum {
    int T[_size];
    int buckets[_size / bucket_size + 1];
public:
    void update(int x, int val) {
        T[x] += val;
        buckets[x / bucket_size] += val;
    }
    int query(int l, int r) {
        int lbucket = l / bucket_size + 1, rbucket = r / bucket_size - 1;
        int scr = 0;
        if (rbucket - lbucket == 2) {
            for (int i = l; i <= r; i++) scr += T[i];
            return scr;
        }
        for (int i = lbucket; i <= rbucket; i++) scr += buckets[i];
        for (int i = l; i < lbucket * bucket_size; i++) scr += T[i];
        for (int i = (rbucket + 1) * bucket_size; i <= r; i++) scr += T[i];
        return scr;
    }
};

int color[maxn + 5];
int color_temp[maxn + 5];
vector <int> G[maxn + 5];
int _size[maxn + 5];
int pre[maxn + 5];
int pre_cnt = 1;
void dfs(int v, int f = -1) {
    pre[v] = pre_cnt++;
    _size[v] = 1;
    for (int i: G[v])
     if (i != f) {
        dfs(i, v);
        _size[v] += _size[i];
    }
}

int ans[maxn + 5];
vector <tii> queries;

const int mo_bucket_size = 300;
bool comp(tii a, tii b) {
    auto [a1, a2, a3, a4] = a;
    auto [b1, b2, b3, b4] = b;
    int bucket_a = a1 / mo_bucket_size;
    if (bucket_a & 1) a2 *= -1;
    int bucket_b = b1 / mo_bucket_size;
    if (bucket_b & 1) b2 *= -1;
    return tii{bucket_a, a2, a3, a4} < tii{bucket_b, b2, b3, b4};
}

bool in_interval[maxn + 5];
int how_many[maxn + 5];
sqrt_sum<maxn + 5, 300> T;

void shift_interval(int &l1, int &r1, int l2, int r2) {
    auto toggle_cell = [&](int x) {
        debug(violet, x);
        static int c;
        c = color[x];
        T.update(how_many[c], -1);
        if (in_interval[x]) how_many[c]--;
        else how_many[c]++;
        T.update(how_many[c], 1);
        in_interval[x] ^= 1;
    };
    auto toggle_all = [&](int a, int b) {
        static int mn, mx;
        mn = min(a, b); mx = max(a, b);
        for (int i = mn; i <= mx; i++) toggle_cell(i);
        toggle_cell(mn);
    };
    toggle_all(l1, l2);
    // toggle_cell(min(l1, l2));
    toggle_all(r1, r2);
    // toggle_cell(max(r1, r2));
    // if (r1 < l2 or r2 < l1) {
    //     toggle_cell(min(r1, r2));
    //     toggle_cell(max(l1, l2));
    // }
    for (int i: {l1, r1, l2, r2}) 
     if ((in_interval[i] and (i < l2 or i > r2)) or (!in_interval[i] and i >= l2 and i <= r2))
     toggle_cell(i);
    l1 = l2;
    r1 = r2;
}

void solve() {
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; i++) cin >> color[i];
 
    for (int i = 1; i < n; i++) {
        static int u, v;
        cin >> u >> v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    dfs(1);

    for (int i = 1; i <= q; i++) {
        static int v, k;
        cin >> v >> k;
        queries.push_back({pre[v], pre[v] + _size[v] - 1, k, i});
    }
    sort(all(queries), comp);

    int prev_l = 0, prev_r = 0;
    how_many[0] = 1;
    for (auto [l, r, k, i]: queries) {
        debug(yellow, prev_l, prev_r);
        debug(green, l, r, k, i);
        shift_interval(prev_l, prev_r, l, r);
        ans[i] = T.query(k, n);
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
