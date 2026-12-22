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
#define violet "\x1b[38;2;190;105;255m"
#define reset "\x1b[0m"
#define bold "\x1b[1m"
#define underline "\x1b[4m"
#define italic "\x1b[3m"
#define strikethrough "\x1b[9m"
#define invert "\x1b[7m"
//#define DEBUG
#ifdef DEBUG
#define fastio()
#define debug(x...) cerr << "[" #x "]: ", [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << reset << "\n"
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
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
#define int long long
typedef long double ld;
int popcount(int x) {
    int scr = 0;
    while (x > 0) {
        scr += x & 1;
        x >>= 1;
    }
    return scr;
}

int unifind[maxn + 5];
inline int find(int x) {return (unifind[x] == x)? x : unifind[x] = find(unifind[x]);}
inline void uni(int a, int b) {unifind[find(a)] = find(b);}

int unifind2[maxn + 5];
inline int find2(int x) {return (unifind2[x] == x)? x : unifind2[x] = find2(unifind2[x]);}
inline void uni2(int a, int b) {unifind2[find2(a)] = find2(b);}

vector <int> x[maxn + 5];
vector <int> y[maxn + 5];
bool x_arr[maxn + 5];
bool y_arr[maxn + 5];

inline namespace Input {
    char buf[BUF_SZ];
    int pos;
    int len;
    char next_char() {
        if (pos == len) {
            pos = 0;
            len = (int)fread(buf, 1, BUF_SZ, stdin);
            if (!len) { return EOF; }
        }
        return buf[pos++];
    }

    int read_int() {
        int x;
        char ch;
        int sgn = 1;
        while (!isdigit(ch = next_char())) {
            if (ch == '-') { sgn *= -1; }
        }
        x = ch - '0';
        while (isdigit(ch = next_char())) { x = x * 10 + (ch - '0'); }
        return x * sgn;
    }
}

inline bool merge(int &u, int &v, bool odd) {
    static bool end;
    end = false;
    if (odd) end = (!x_arr[u]) && (!x_arr[v]);
    else end = !y_arr[u] && !y_arr[v];
    if (end) return true;
    if (odd) y_arr[u] = y_arr[v] = false;
    else x_arr[u] = x_arr[v] = false;

    debug(yellow, u, v, x_arr[u], x_arr[v], y_arr[u], y_arr[v]);
    debug(cyan, x[find2(u)]);
    debug(cyan, x[find2(v)]);
    debug(green, y[find(u)]);
    debug(green, y[find(v)]);

    if (odd) {
        if (x_arr[u] && !x_arr[v]) {
            debug(blue, "u & !v");
            debug(blue, x[find2(u)]);
            for (int i: x[find2(u)])
             x_arr[i] = false;
            x[find2(u)].clear();
        } 
        if (!x_arr[u] && x_arr[v]) {
            debug(blue, "!u & v");
            for (int i: x[find2(v)])
             x_arr[i] = false;
            x[find2(v)].clear();
        }
    } else {
        if (y_arr[u] && !y_arr[v]) {
            debug(blue, "u & !v");
            for (int i: y[find(u)])
             y_arr[i] = false;
            y[find(u)].clear();
        }
        if (!y_arr[u] && y_arr[v]) {
            debug(blue, "!u & v");
            for (int i: y[find(v)])
             y_arr[i] = false;
            y[find(v)].clear();
        }
    }

    if (y[find(u)].size() <= y[find(v)].size()) {
        debug(gray, "yu");
        for (int i: y[find(u)])
         if (y_arr[i])
         y[find(v)].push_back(i);
        // y[find(u)].clear();
        uni(u, v);
    } else {
        debug(gray, "yv");
        for (int i: y[find(v)])
         if (y_arr[i])
         y[find(u)].push_back(i);
        // y[find(v)].clear();
        uni(v, u);
    }
    if (x[find2(u)].size() <= x[find2(v)].size()) {
        debug(gray, "xu");
        for (int i: x[find2(u)]) {
            // debug(i);
            if (x_arr[i]) {
                // debug(i);
                x[find2(v)].push_back(i);
                // debug(x[find2(v)]);
            }
        }
        // x[find2(u)].clear();
        uni2(u, v);
    } else {
        debug(gray, "xv");
        for (int i: x[find2(v)])
         if (x_arr[i])
         x[find2(u)].push_back(i);
        // x[find2(v)].clear();
        uni2(v, u);
    }

    debug(violet, find(u), find(v), x_arr[u], x_arr[v], y_arr[u], y_arr[v]);
    debug(cyan, x[find2(u)]);
    debug(cyan, x[find2(v)]);
    debug(green, y[find(u)]);
    debug(green, y[find(v)]);

    return false;
}

inline void solve() {
    int n = read_int();
    for (int i = 1; i <= n; i++) {
        x_arr[i] = y_arr[i] = true;
        x[i].push_back(i);
        y[i].push_back(i);
        unifind[i] = unifind2[i] = i;
    }
    for (int i = 1; i < n; i++) {
        static int u, v;
        u = read_int(), v = read_int();
        #ifdef DEBUG
        if (i & 1) cerr << red << "==============\n" << reset;
        #endif
        if (merge(u, v, i & 1)) {
            cout << i << "\n";
            return;
        }
    }
    cout << "-1\n";
}

signed main() {
    if (maxn + 0 == 0) {
        cerr << "WARNING - maxn is undefined\n";
        cin.get();
    }
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
