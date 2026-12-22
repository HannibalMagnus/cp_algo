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
#define maxn 1'000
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

template <const int base>
class Tree {
    int T[base << 1];
    int lazy[base << 1];
    void prop_lazy(int v) {
        T[v] += lazy[v];
        if (v < base) {
            lazy[2 * v] += lazy[v];
            lazy[2 * v + 1] += lazy[v];
        }
        lazy[v] = 0;
    }
    int a, b, c;
    int que(int v = 1, int l = 0, int r = base - 1) {
        prop_lazy(v);
        if (r < a || b < l) return 0;
        if (a <= l && r <= b) return T[v];
        // if (v >= base) {
            // debug(blue, a, b, l, r, v);
        // }
        int mid = (l + r) / 2;
        // debug(orange, mid);
        return max(que(2 * v, l, mid), que(2 * v + 1, mid + 1, r));
    }
    int upd(int v = 1, int l = 0, int r = base - 1) {
        prop_lazy(v);
        if (r < a || b < l) return T[v];
        if (a <= l && r <= b) {
            // debug(blue, a, b, l, r);
            lazy[v] = c;
            prop_lazy(v);
            return T[v];
        }
        int mid;
        mid = (l + r) / 2;
        return T[v] = max(upd(2 * v, l, mid), upd(2 * v + 1, mid + 1, r));
    }
    public:
    int query(int l, int r) {
        a = l; b = r;
        return que();
    }
    void update(int l, int r, int val) {
        a = l; b = r; c = val;
        upd();
    }
};/*
class Tree {
    int T[base];
    public:
    void update(int l, int r, int val) {
        for (int i = l; i <= r; i++) T[i] += val;
    }
    int query(int l, int r) {
        int res = 0;
        for (int i = l; i <= r; i++) res = max(res, T[i]);
        return res;
    }
};*/

char field[maxn + 5][maxn + 5];
int dist[maxn + 5][maxn + 5];

void prep(int n) {
    for (int i = 0; i <= n + 1; i++) field[i][0] = field[i][n + 1] = field[0][i] = field[n + 1][i] = '#';
}

void bfs() {
    queue <pii> q;
    q.push({1, 1});
    while (!q.empty()) {
        auto [i, j] = q.front();
        q.pop();
        debug(green, i, j, dist[i][j]);
        vector <pii> d = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        for (auto [di, dj]: d) {
            static char f;
            f = field[i + di][j + dj];
            // debug(orange, i + di, j + dj, f, dist[i + di][j + dj]);
            if (f != '#' && f != 'Z' && dist[i + di][j + dj] == 0) {
                dist[i + di][j + dj] = dist[i][j] + 1;
                q.push({i + di, j + dj});
            }
        }
    }
}

int order[maxn + 5][maxn + 5];

void set_order(int n) {
    vector <tuple <int, int, int> > ord;
    for (int i = 1; i <= n; i++)
     for (int j = 1 ; j <= n; j++)
     ord.push_back({dist[i][j], i, j});
    sort(all(ord));
    for (int ind = 1; ind <= n * n; ind++) {
        auto [d, i, j] = ord[ind - 1];
        order[i][j] = ind;
    }
}

Tree <1 << 5> T;

void toggle(int i, int j) {
    int val = dist[i][j];
    int d = 1;
    if (field[i][j] == 'F') {
        val = -val;
        d = -1;
        field[i][j] = '.';
    } else {
        field[i][j] = 'F';
    }
    int ind = order[i][j];
    debug(cyan, i, j, val, d, field[i][j], ind);
    debug(violet, T.query(ind, ind));
    T.update(ind, ind, val);
    T.update(0, ind - 1, d);
    debug(violet, T.query(ind, ind));
}

void solve() {
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; i++) {
        static string s;
        cin >> s;
        for (int j = 1; j <= n; j++) field[i][j] = s[j - 1];
    }
    prep(n);
    bfs();
    set_order(n);
    for (int i = 1; i <= n; i++)
     for (int j = 1; j <= n; j++)
     if (field[i][j] == 'F') {
        field[i][j] = '.';
        toggle(i, j);
    }
    cout << T.query(1, n * n) << "\n";
    while (q--) {
        static int i, j;
        cin >> i >> j;
        toggle(i, j);
        cout << T.query(1, n * n) << "\n";
    }
}

signed main() {
    asrt(maxn + 0 != 0);
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
