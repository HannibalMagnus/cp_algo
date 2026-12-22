#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <unordered_map>
#include <assert.h>
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/trie_policy.hpp>
//using namespace __gnu_pbds

using namespace std;

template<class A, class B>
ostream& operator<<(ostream& o, const pair<A, B>& p) {
    return o << '(' << p.first << ", " << p.second << ')';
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
//#define DEBUG
#ifdef DEBUG
#define fastio()
#define debug(x...) cerr << "[" #x "]: ", [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << '\n'
#define asrt(x) if (!(x)) { cerr << "Check failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
#define asrt(x)
#endif
#define pii pair<int,int>
#define inf 2'000'000'000
#define llinf 8'000'000'000'000'000'000
#define mod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define eps 0.00000000001
#define all(x) x.begin(),x.end()
#define maxn 200'000
typedef long long ll;
typedef long double ld;

int xi[maxn + 5], yi[maxn + 5];

vector <tuple <int, int, int> > moves;

int bs(tuple <int, int, int> x, int n) {
    int l = 0, r = n + 1;
    while (l < r) {
        int mid = (l + r + 1) / 2;
        if (moves[mid] < x) l = mid;
        else r = mid - 1;
    }
    return l;
}

bool query(int x, int y, int l, int r, int n) {
    debug(x, y, l, r);
    auto [x1, y1, t1] = moves[bs({x, y, l}, n)];
    if (x1 == x && y1 == y && t1 < l) return true;
    auto [x2, y2, t2] = moves[bs({x, y, r}, n) + 1];
    if (x2 == x && y2 == y && r <= t2) return true;
    // y -= yi[r] - yi[l] + 2 * (y - yi[r]);
    // x -= xi[r] - xi[l] + 2 * (x - xi[r]);
    x = xi[r] + xi[l - 1] - x;
    y = yi[r] + yi[l - 1] - y;
    debug(x, y);
    auto [x3, y3, t3] = moves[bs({x, y, r + 1}, n)];
    if (x3 == x && y3 == y && l <= t3 && t3 <= r) return true;
    return false;
}

void solve() {
    int n, q;
    cin >> n >> q;
    string s;
    cin >> s;
    s = '#' + s;
    int x = 0, y = 0;
    for (int i = 0; i <= n; i++) {
        char c = s[i];
        x += (c == 'R')? 1 : (c == 'L')? -1 : 0;
        y += (c == 'U')? 1 : (c == 'D')? -1 : 0;
        moves.push_back({x, y, i});
        xi[i] = x;
        yi[i] = y;
    }
    moves.push_back({-inf, -inf, -inf});
    moves.push_back({inf, inf, inf});
    sort(all(moves));
    for (auto [xm, ym, tm] : moves) debug(xm, ym, tm);
    for (int i = 0; i <= n; i++) debug(i, xi[i], yi[i]);
    while (q--) {
        int a, b, c, d;
        cin >> a >> b >> c >> d;
        cout << (query(a, b, c, d, n)? "YES\n" : "NO\n");
    }
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    while (t--) solve();
}
