#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <unordered_map>
#include <map>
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
#define maxn 500'000
typedef long long ll;
typedef long double ld;

const int base = 1 << 21;
class Tree{
    pair <int, int> T[base << 1];
    public:
    void update(int x, int val = 0) {
        x += base;
        T[x] = {val, base - x};
        while (x > 0) {
            x >>= 1;
            T[x] = max(T[2 * x], T[2 * x + 1]);
        }
    }
    pair <int, int> query(int a, int b) {
        a += base;
        b += base;
        pair <int, int> scr = {0, 0};
        while (a <= b) {
            // if (a & 1) scr += T[a];
            // if (!(b & 1)) scr += T[b];
            scr = max({scr, T[a], T[b]});
            a = (a + 1) >> 1;
            b = (b - 1) >> 1;
        }
        return scr;
    }
};

Tree dp0, dp1, dp2;

/*
dp0 - all assigned to overlapping lectures
dp1 - all assigned to overlapping lectures and one free unassigned val+1
dp2 - all assigned to one free lecture (randki) val+1
dp[i] - all assigned ending at i
*/

map <int, bool> scl;
unordered_map <int, int> scale;
void make_scale() {
    int i = 1;
    for (auto [key, val]: scl) scale[key] = i++;
}

vector <pair <int, int> > lectures;

void solve() {
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        int a, b;
        scanf("%d%d", &a, &b);
        lectures.push_back({b, a});
        scl[b] = scl[a] = true;
    }
    make_scale();
    sort(all(lectures));
    for (int i = 0; i < n; i++) {
        // debug(lectures[i]);
        lectures[i].first = scale[lectures[i].first];
        lectures[i].second = scale[lectures[i].second];
        debug(lectures[i].second, lectures[i].first);
    }
    for (auto [end, start]: lectures) {
        auto [x1, x2] = dp0.query(0, start);
        auto [y1, y2] = dp1.query(0, start);
        auto [z1, z2] = dp2.query(0, start);
        dp0.update(end, y1);
        dp1.update(-x2, x1 + 1);
        dp2.update(end, z1 + 1);
        debug(start, end);
        debug(make_pair(x1, x2), make_pair(y1, y2), make_pair(z1, z2));
        debug(make_pair(end, y1), make_pair(-x2, x1 + 1), make_pair(end, z1 + 1));
    }
    int x = max(dp0.query(0, base - 1).first, dp2.query(0, base - 1).first - 1);
    printf("%d\n", x);
    for (int i = 0; i < x; i++) printf("%d %d\n", i + 1, n);
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    while (t--) solve();
}