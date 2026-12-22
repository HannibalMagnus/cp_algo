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
#define ntmod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define eps 0.00000000001
#define all(x) x.begin(),x.end()
#define rev(x) x.rbegin(),x.rend()
#define decrease(x) x,vector<x>,greater<x>
#define bits(x) ((x==0)?0:32-__builtin_clz(x))
#define arrsize(x) (sizeof(x)/sizeof(x[0]))
#define maxn 10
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

bool adj[maxn + 5][maxn + 5];

inline bool check(vector <int> &v) {
    if (v[0] == 2 && v.back() == 3) debug(yellow, v);
    for (int i = 0; i < (int)v.size() - 1; i++)
     if (!adj[v[i]][v[i + 1]])
     return false;
    if (!adj[v[0]][v.back()]) return false;
    for (int i = 0; i < (int)v.size() - 2; i++)
     for (int j = i + 2; j < (int)v.size(); j++)
     if (adj[v[i]][v[j]] && !(i == 0 && j == v.size() - 1))
     return false;
    return true;
}

inline void solve() {
    int n, r;
    cin >> n >> r;
    for (int i = 1; i <= r; i++) {
        int a, b;
        cin >> a >> b;
        adj[a][b] = adj[b][a] = true;
    }
    for (int i = 1; i <= n; i++)
     for (int j = 1; j <= n; j++)
     debug(cyan, i, j, adj[i][j]);
    vector <int> v;
    for (int i = 1; i <= n; i++) v.push_back(i);
    do {
        static vector <int> v2;
        v2.clear();
        for (int k = 1; k <= n; k++) {
            v2.push_back(v[k - 1]);
            if (k >= 4) if (check(v2)) {
                for (auto i: v2) cout << i << " ";
                cout << "\n";
                return;
            }
        }
    } while(next_permutation(all(v)));
    cout << "no\n";
}

signed main() {
    asrt(maxn + 0 != 0);
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
