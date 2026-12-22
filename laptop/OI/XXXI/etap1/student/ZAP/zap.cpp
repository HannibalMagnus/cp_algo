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
    tuple <int, int, int> T[base << 1];
    public:
    void update(int x, tuple <int, int, int> val) {
        x += base;
        // T[x] = max(val, T[x]);
        if (get<0>(val) > get<0>(T[x])) T[x] = val;
        while (x > 0) {
            x >>= 1;
            T[x] = max(T[2 * x], T[2 * x + 1]);
        }
    }
    tuple <int, int, int> query(int a, int b) {
        a += base;
        b += base;
        tuple <int, int, int> scr = {0, 0, 0};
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

Tree dp0, dp1, dp2, dp3, dp4;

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

vector <tuple <int, int, int> > lectures;
vector <pair <int, int> > lect_ind;

void solve() {
    int n;
    scanf("%d", &n);
    if (n == 1) {
        printf ("0\n");
        exit(0);
    }
    for (int i = 0; i < n; i++) {
        int a, b;
        scanf("%d%d", &a, &b);
        lectures.push_back({b, a, i});
        lect_ind.push_back({a, b});
        scl[b] = scl[a] = true;
    }
    make_scale();
    sort(all(lectures));
    for (int i = 0; i < n; i++) {
        // debug(lectures[i]);
        get<0>(lectures[i]) = scale[get<0>(lectures[i])];
        get<1>(lectures[i]) = scale[get<1>(lectures[i])];
        lect_ind[i].first = scale[lect_ind[i].first];
        lect_ind[i].second = scale[lect_ind[i].second];
        // debug(lectures[i].second, lectures[i].first);
    }
    for (auto [end, start, ind]: lectures) {
        auto [x1, x2, x3] = dp0.query(0, start);
        auto [y1, y2, y3] = dp1.query(0, start);
        auto [z1, z2, z3] = dp2.query(0, start);
        auto [w1, w2, w3] = dp3.query(0, start);
        auto [t1, t2, t3] = dp4.query(0, start);
        dp0.update(end, {y1, -end, -ind});
        dp1.update(-w2, {w1 + 1, w2, -ind});
        dp2.update(end, {z1 + 1, -end, -ind});
        dp3.update(min(end, -t2), {t1, min(end, -t2), -ind});
        dp4.update(-z2, {z1 + 1, z2, -ind});
        debug(start, end, -ind);
        debug(make_pair(x1, x2), x3, make_pair(y1, y2), y3, make_pair(z1, z2), z3);
        debug(make_pair(end, y1), make_pair(-x2, x1 + 1), make_pair(end, z1 + 1));
    }
    int mxdp0 = get<0>(dp0.query(0, base - 1));
    int mxdp2 = get<0>(dp2.query(0, base - 1));
    int mxdp3 = get<0>(dp3.query(0, base - 1));
    // if (mxdp0 >= mxdp2 - 1) {
    //     printf("%d\n", mxdp0);
    //     auto x = dp0.query(0, base - 1);
    //     auto y = dp1.query(0, lect_ind[-get<2>(x)].first);
    //     int cnt = n;
    //     while (get<0>(x) > 0) {
    //         auto [x1, x2, x3] = x; x3 = -x3;
    //         auto [y1, y2, y3] = y; y3 = -y3;
    //         debug(x1, x2, x3);
    //         debug(y1, y2, y3);
    //         printf("%d %d\n", x3 + 1, y3 + 1);
    //         x = dp0.query(0, lect_ind[y3].first);
    //         y = dp1.query(0, lect_ind[-get<2>(x)].first);
    //         if (!cnt--) exit(1);
    //     }

    // } else {
    //     printf("%d\n", mxdp2 - 1);
    //     auto x = dp2.query(0, base - 1);
    //     auto [x1, x2, x3] = x;
    //     int spare = -x3;
    //     debug(x1, x2, x3);
    //     x = dp2.query(0, lect_ind[spare].first);
    //     while (get<0>(x) > 0) {
    //         auto [dum1, dum2, index] = x; index = -index;
    //         printf("%d %d\n", index + 1, spare + 1);
    //         x = dp2.query(0, lect_ind[index].first);
    //     }
    // }
    printf("%d\n", max({mxdp0, mxdp2, mxdp3}));
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    while (t--) solve();
}