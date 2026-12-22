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

bool vis[maxn + 5][maxn + 5];

bool check_if_good(int n, int m, int d, int p) {
    for (int i = 0; i < n; i++)
     for (int j = 0; j < m; j++)
     vis[i][j] = false;
    int ind = 0;
    int i = 0, j = 0;
    while (true) {
        vis[i][j] = true;
        if (ind < d) i = (i + 1) % n;
        else j = (j + 1) % m;
        ind = (ind + 1) % (d + p);
        if (ind == 0 && i == 0 && j == 0) break;
    }
    for (int k = 0; k < n; k++) 
     for (int l = 0; l < m; l++)
     if (!vis[k][l])
     return false;
    return true;
}

void possible_solvers(int n, int m) {
    vector <tuple <int, int, int> > v;
    cout << n << " " << m << " " << gcd(n, m) << " | ";
    for (int i = 1; i < n; i++)
     for (int j = 1; j < m; j++)
     if (check_if_good(n, m, i, j))
     v.push_back({i + j, i, j});
    sort(all(v));
    // for (auto [s, i, j]: v)
    //  cout << i << " " << j << "; ";
    auto [s, i, j] = v[0];
    // cout << i << " " << j;
    if (i + j != gcd(n, m)) cout << "===================";
    else cout << "'";
    cout << "\n";
}

void solve() {
    for (int i = 2; i < 50; i++)
     for (int j = 2; j <= i; j++)
     if (gcd(i, j) > 1) {
        // possible_solvers(i, j);
        int d = gcd(i, j);
        bool b1 = !check_if_good(i, j, d - 1, 1);
        bool b2 = !check_if_good(i, j, 1, d - 1);
        if (b1 && b2) {
            cout << i << " " << j << " fsdfshjfjndskjaasdkj  \n";
            break;
        }
        if (b1) cout << "'";
        if (b2) cout << ".";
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
