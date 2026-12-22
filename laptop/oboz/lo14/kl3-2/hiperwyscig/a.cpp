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

ll hash_rand[maxn + 5][maxd + 5];
ll hash_v[maxn + 5];

int unifind[maxn + 5][maxd + 5];
vector <int> children[maxn + 5][maxd + 5];
int find(int x, int d) {return (unifind[x][d] == x)? x : unifind[x][d] = find(unifind[x][d], d);}
void uni(int a, int b, int d) {
    debug(yellow, a, b, d);
    a = find(a, d);
    b = find(b, d);
    if (children[a][d].size() > children[b][d].size()) swap(a,b);
    debug(yellow, a, b);
    debug(cyan, children[a][d]);
    debug(cyan, children[b][d]);
    for (int i: children[a][d]) {
        hash_v[i] ^= hash_rand[a][d] ^ hash_rand[b][d];
        children[b][d].push_back(i);
    }
    children[a][d].clear();
    unifind[a][d] = b;
}

void solve() {
    srand(chrono::high_resolution_clock::now().time_since_epoch().count());
    int d, n, m;
    cin >> d >> n >> m;
    for (int i = 1; i <= n; i++) {
        unifind[i][0] = i;
        children[i][0] = {i};
        for (int j = 1; j <= d; j++) {
            hash_rand[i][j] = (rand() + (ll)rand() * RAND_MAX) % llinf;
            debug(blue, hash_rand[i][j], i, j);
            hash_v[i] ^= hash_rand[i][j];
            unifind[i][j] = i;
            children[i][j] = {i};
        }
    }
    ll scr = n;
    for (int i = 1; i <= m; i++) {
        int u, v, k;
        cin >> u >> v >> k;
        if (find(u, k) != find(v, k)) {
            uni(u, v, k);
            if (hash_v[u] == hash_v[v]) {
                int cu = children[find(u, 0)][0].size();
                int cv = children[find(v, 0)][0].size();
                scr += 2 * cu * cv;
                uni(u, v, 0);
            }
        }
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
