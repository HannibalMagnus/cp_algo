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
#define maxn 5'000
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
class Union_find {
    int unifind[_size];
    int count[_size];
    public:
    Union_find() {
        iota(unifind, unifind + _size, 0);
        fill(count, count + _size, 1);
    }
    int find(int x) {
        return (unifind[x] == x)? x : unifind[x] = find(unifind[x]);
    }
    int uni(int a, int b) {
        if (find(a) == find(b)) return 0;
        int ac = count[find(a)];
        int bc = count[find(b)];
        if (ac > bc) swap(a, b);
        // ll s = ac + bc;
        // int scr = s * s - (ac * ac + bc * bc);
        int scr = 2 * ac * bc;
        debug(green, s, ac, bc, scr);
        count[find(b)] += count[find(a)];
        unifind[find(a)] = find(b);
        return scr;
    }
};

Union_find <maxn + 5> unifind[maxn + 5];

// int un_merged[maxn + 5][maxn + 5];

void solve() {
    srand(814*753);

    int d, n, m;
    cin >> d >> n >> m;
    // for (int i  = 1; i <= n; i++)
    //  for (int j = 1; j <= n; j++)
    //  un_merged[i][j] = d;
    vector <int> order(d);
    iota(all(order), 1);
    random_shuffle(all(order));

    int scr = n;
    for (int i = 1; i <= m; i++) {
        int u, v, k;
        cin >> u >> v >> k;
        if (u > v) swap(u, v);
        debug(cyan, u, v, unifind[k].find(u), unifind[k].find(v));
        unifind[k].uni(u, v);
        int un_merged = d;
        if (unifind[0].find(u) != unifind[0].find(v)) {
            for (int j: order) {
                if (unifind[j].find(u) == unifind[j].find(v))
                 un_merged--;
                else
                 break;
            }
            random_shuffle(all(order));
        }
        debug(yellow, un_merged);
        if (un_merged == 0)
         scr += unifind[0].uni(u, v);
        cout << scr << "\n";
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
