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
#define maxn 5000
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

int unifind[maxn + 5];
int find(int x) {return (unifind[x] == x)? x : unifind[x] = find(unifind[x]);}
void uni(int a, int b) {
    unifind[find(a)] = find(b);
}

string arr[maxn + 5];

int visited[maxn + 5][maxn + 5];
void dfs(int i, int j, int fi, int fj, int x = 0) {
    // if (fi == 2 and fj == 3) debug(green, i, j, x);
    visited[i][j] = x;
    int x2 = x;
    for (int di: {-1, 0, 1})
     for (int dj: {-1, 0, 1})
     if (abs(di) + abs(dj) == 1) {
        if (i + di == fi and j + dj == fj) continue;
        if (visited[i + di][j + dj]) continue;
        if (arr[i + di][j + dj] != '#') continue;
        if (x == 0) x2++;
        dfs(i + di, j + dj, fi, fj, x2);
    }
}

bool check(int n, int m, int xi, int xj) {
    arr[xi][xj] = '.';
    dfs(xi, xj, xi, xj);
    for (int i = 1; i <= n; i++)
     for (int j = 1; j <= m; j++) {
        if (visited[i][j] == 2) return true;
        visited[i][j] = 0;
    }
    arr[xi][xj] = '#';
    return false;
}

void solve() {
    int n, m;
    cin >> n >> m;
    arr[0].resize(m + 2, '.');
    arr[n + 1].resize(m + 2, '.');
    int cnt = 0;
    for (int i = 1; i <= n; i++) {
        cin >> arr[i];
        arr[i] = " " + arr[i] + " ";
        // for (int j = 1; j <= m; j++) {
        //     cnt += arr[i][j] == '#';
        //     // debug(yellow, i, j);
        //     unifind[i * m + j] = i * m + j;
        //     auto connect = [&](int a, int b) {
        //         // debug(green, a, b);
        //         if (find(i * m + j) == find(a * m + b)) {
        //             // debug(cyan, i, j, a, b);
        //             cout << "2\n";
        //             exit(0);
        //         }
        //         uni(i * m + j, a * m + b);
        //     };
        //     if (arr[i][j] == '#') {
        //         if (arr[i - 1][j] == '#') connect(i - 1, j);
        //         if (arr[i][j - 1] == '#') connect(i, j - 1);
        //     }
        // }
    }
    for (int i = 1; i <= n; i++)
     for (int j = 1; j <= m; j++)
     if (arr[i][j] == '#') {
        cnt++;
        if (check(n, m, i, j)) {
            cout << "1\n";
            exit(0);
        }
    }
    if (cnt <= 2) cout << "-1\n";
    else cout << "2\n";
}

signed main() {
    asrt(maxn + 0 != 0);
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
