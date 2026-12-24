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

int where[maxn + 5];
vector <int> start[maxn + 5];

vector <pii> res;

pii mn[maxn + 5];
pii big_problemo(int n, int m) {
    for (int i = 0; i <= n; i++) mn[i] = {inf, inf};
    for (int i = 1; i <= m; i++) {
        debug(cyan, i, start[i].back());
        debug(orange, mn[start[i].back()]);
        mn[start[i].back()] = min(mn[start[i].back()], {start[i].size(), i});
        debug(yellow, mn[start[i].back()]);
    }
    for (int i = 2; i <= n; i++) mn[i] = min(mn[i], mn[i - 1]);
    int mn_val = inf;
    pii scr = {-1, -1};
    for (int i = 1; i <= m; i++) {
        auto [s, j] = mn[start[i][0] - 1];
        debug(green, i, start[i][0], s, j);
        if (mn_val > s + (int)start[i].size()) {
            mn_val = s + start[i].size();
            scr = {i, j};
        }
    }
    return scr;
}

void solve() {
    int n, m;
    cin >> n >> m;
    int empty = 0;
    int one = 0;
    for (int i = 1; i <= m; i++) {
        static int k;
        cin >> k;
        if (k == 0) empty = i;
        debug(yellow, k);
        while (k--) {
            int a;
            cin >> a;
            start[i].push_back(a);
            where[a] = i;
            debug(orange, a, i);
            if (one == i)
             if (where[a - 1] != i)
             one = 0;
            if (a == 1) one = i;
        }
    }
    debug(green, empty, one);
    if (one) {
        for (int i = 1; i <= n; i++) {
            debug(cyan, i, where[i]);
            if (where[i] != one)
             res.push_back({where[i], one});
        }
    } else if (empty) {
        for (int i = 1; i <= n; i++) res.push_back({where[i], empty});
    } else {
        auto [b, a] = big_problemo(n, m);
        debug(violet, a, b);
        if (a == -1) {
            cout << "-1\n";
            return;
        }
        for (int i = 0; i < (int)start[b].size(); i++) {
            where[start[b][i]] = a;
            res.push_back({b, a});
        }
        for (int i = 1; i <= n; i++) res.push_back({where[i], b});
    }
    cout << res.size() << "\n";
    for (auto [a, b]: res) cout << a << " " << b << "\n";
}

signed main() {
    asrt(maxn + 0 != 0);
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}