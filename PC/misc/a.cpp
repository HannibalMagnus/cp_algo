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
#define maxd 200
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

unordered_map <ll, int> cnt;

ll hash_rand[maxd + 5][maxn + 5];
ll hash_v[maxn + 5];
ll scr = 0;

int unifind[maxd + 5][maxn + 5];
vector <int> children[maxd + 5][maxn + 5];
inline int find(int x, int d) {return (unifind[d][x] == x)? x : unifind[d][x] = find(unifind[d][x], d);}
inline void uni(int a, int b, int d) {
    debug(yellow, a, b, d);
    auto &cda = children[d][a];
    auto &cdb = children[d][b];
    a = find(a, d);
    b = find(b, d);
    if (children[d][a].size() > children[d][b].size()) {swap(a,b); swap(cda, cdb);}
    debug(yellow, a, b);
    // debug(cyan, children[a][d]);
    // debug(cyan, children[b][d]);
    for (int &i: children[d][a]) {
        auto &it1 = cnt[hash_v[i]];
        scr -= (it1 << 1) - 1;
        it1--;
        hash_v[i] ^= hash_rand[d][a] ^ hash_rand[d][b];
        int tmp = ++cnt[hash_v[i]];
        scr += (tmp << 1) - 1;
        children[d][b].push_back(i);
    }
    unifind[d][a] = b;
}

void solve() {
    srand(chrono::high_resolution_clock::now().time_since_epoch().count());
    int d, n, m;
    cin >> d >> n >> m;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= d; j++) {
            hash_rand[j][i] = (rand() + (ll)rand() * RAND_MAX) % llinf;
            // debug(blue, hash_rand[i][j], i, j);
            hash_v[i] ^= hash_rand[j][i];
            unifind[j][i] = i;
            children[j][i] = {i};
        }
        cnt[hash_v[i]]++;
    }
    scr = n;
    for (int i = 1; i <= m; i++) {
        static int u, v, k;
        cin >> u >> v >> k;
        if (find(u, k) != find(v, k))
         uni(u, v, k);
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