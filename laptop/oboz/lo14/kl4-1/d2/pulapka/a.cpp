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
#define maxn 1'000'000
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

template <int base>
class Tree {
    int T[base << 1];
    public:
    void update(int x, int val) {
        x += base;
        T[x] += val;
        while (x >>= 1) T[x] = T[2 * x] + T[2 * x + 1];
    }
    int query(int l, int r) {
        int res = 0;
        l += base; r += base;
        while (l <= r) {
            if (l & 1) res += T[l];
            if (!(r & 1)) res += T[r];
            l = (l + 1) >> 1;
            r = (r - 1) >> 1;
        }
        return res;
    }
};

vector <int> g[maxn + 5];
int parent[maxn + 5];
vector <int> children[maxn + 5];
void root(int v, int f = 0) {
    children[f].push_back(v);
    parent[v] = f;
    for (auto i: g[v])
     if (i != f)
     root(i, v);
}

int find_leave_cost(int v) {
    pii mx = {1, 1};
    for (auto i: children[v]) {
        int c = find_leave_cost(i);
        mx = max({mx, {mx.first, c}, {c, mx.first}});
    }
    int res = mx.second + children[v].size();
    debug(orange, mx, v, res);
    return res;
}

vector <int> costs[maxn + 5];

int find_costs(int v, int pre = -1, int d = 0) {
    if (parent[v] == 0) return d;
    for (auto i: children[v])
     if (i != pre)
     costs[d].push_back(find_leave_cost(i));
    return find_costs(parent[v], v, d + 1);
}

int temp[maxn + 5];

Tree <1 << 20> T;

bool check(int x, int tl) {
    int c = 0;
    for (int i = 0; i < tl; i++) {
        debug(yellow, i, temp[i]);
        for (int j: costs[i]) {
            if (j + temp[i] - 1 + c >= x) c++;
            debug(cyan, j, c);
        }
        debug(green, c, i);
        if (c > i + 1 || c >= x) return true;
    }
    return false;
}

int bs(int mx, int tl) {
    int l = 0;
    int r = mx;
    while (l < r) {
        int mid = (l + r + 1) / 2;
        bool b = check(mid, tl);
        debug(violet, l, r, mid, b);
        if (b) l = mid;
        else r = mid - 1;
    }
    return l;
}

void solve() {
    int n, t, m;
    cin >> n >> t >> m;
    for (int i = 1; i < n; i++) {
        static int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    root(t);
    int tl = find_costs(m);
    for (int i = tl - 1; i >= 0; i--) {
        sort(all(costs[i]));
        temp[i] = costs[i].size() + temp[i + 1];
    }
    cout << bs(2 * n, tl) << "\n";
}

signed main() {
    asrt(maxn + 0 != 0);
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
