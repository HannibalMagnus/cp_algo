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

vector <tuple <string, int, int> > v1;
vector <tuple <string, int, int> > v2;

int where[maxn + 5];
int where2[maxn + 5][2];

Tree <1 << 20> T;

vector <tuple <int, int, int, int> > events;
// point:  y, 0, x, 0
//interval: y, +-ind, x1, x2

int res[maxn + 5];

void parse_events() {
    for (auto [a, b, c, d]: events) {
        if (b == 0) T.update(c, 1);
        else {
            res[abs(b)] += (b / abs(b)) * T.query(min(d, c), max(d, c));
        }
    }
}

void solve() {
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        string s;
        cin >> s;
        v1.push_back({s + 'A', i, -1});
        s = {rev(s)};
        v2.push_back({s + 'A', i, -1});
    }
    for (int i = 1; i <= m; i++) {
        string p, q;
        cin >> p >> q;
        q = {rev(q)};
        v1.push_back({p, i, 0});
        v1.push_back({p + 'Z', i, 1});
        v2.push_back({q, i, 0});
        v2.push_back({q + 'Z', i, 1});
    }
    sort(all(v1));
    sort(all(v2));
    for (int i = 0; i < (int)v1.size(); i++) {
        auto &[s, j, t] = v1[i];
        if (t == -1) where[j] = i;
        else where2[j][t] = i;
    }
    for (int i = 0; i < (int)v2.size(); i++) {
        auto &[s, j, t] = v2[i];
        if (t == -1) {
            events.push_back({i, 0, where[j], 0});
        } else {
            int x1 = where2[j][0];
            int x2 = where2[j][1];
            if (t == 0) events.push_back({i, -j, x1, x2});
            else events.push_back({i, j, x1, x2});
        }
    }
    sort(all(events));
    parse_events();
    for (int i = 1; i <= m; i++) cout << res[i] << "\n";
}

signed main() {
    asrt(maxn + 0 != 0);
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
