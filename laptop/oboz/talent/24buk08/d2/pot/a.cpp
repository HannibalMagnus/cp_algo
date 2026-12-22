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
//#define DEBUG
#ifdef DEBUG
#define fastio()
#define debug(x...) cerr << "[" #x "]: ", [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << '\n'
#define asrt(x) if (!(x)) { cerr << "Assertion failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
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
typedef long long ll;
typedef long double ld;

int read() {
    int scr = 0;
    char c = getchar_unlocked();
    while (c != ' ' && c != '\n' && c != EOF) {
        scr *= 10;
        scr += c - '0';
        c = getchar_unlocked();
    }
    return scr;
}

ll conv(int a, int b) {return (ll)a * INT32_MAX + b;}

int xk, yk;

vector<int> g[2][maxn + 5];
int visited[maxn + 5][2];

int bfs(int xp, int yp) {
    queue <tuple <int, int, int> > q;
    q.push({xp, yp, 0});
    visited[xp][0] = visited[yp][1] = true;
    while (!q.empty()) {
        auto [x, y, d] = q.front();
        q.pop();
        if (x == xk || y == yk) return d;
        for (int i: g[0][x])
         if (!visited[i][1]) {
            q.push({x, i, d + 1});
            visited[i][1] = true;
        }
        for (int i: g[1][y])
         if (!visited[i][0]) {
            q.push({i, y, d + 1});
            visited[i][0] = true;
        }
    }
    return -1;
}

unordered_map <int, int> sx, sy;
int cx = 1, cy = 1;

void solve() {
    int n = read(), xp = read(), yp = read(); xk = read(); yk = read();
    for (int i = 1; i <= n; i++) {
        int x = read(), y = read();
        if (!sx[x]) sx[x] = cx++;
        if (!sy[y]) sy[y] = cy++;
        x = sx[x];
        y = sy[y];
        g[0][x].push_back(y);
        g[1][y].push_back(x);
    }
    if (!sx[xp]) sx[xp] = cx++;
    if (!sy[yp]) sx[yp] = cy++;
    if (!sx[xk]) sx[xk] = cx++;
    if (!sy[yk]) sx[yk] = cy++;
    xp = sx[xp];
    yp = sy[yp];
    xk = sx[xk];
    yk = sy[yk];
    cout << bfs(xp, yp) << "\n";
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
