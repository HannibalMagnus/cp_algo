#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <unordered_map>
#include <assert.h>
#include <set>
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/trie_policy.hpp>
//using namespace __gnu_pbds

using namespace std;

template<class A, class B>
ostream& operator<<(ostream& o, const pair<A, B>& p) {
    return o << '(' << p.first << ", " << p.second << ')';
}
ostream& operator<<(ostream& o, const tuple<int, int, int>& t) {
    auto [t1, t2, t3] = t;
    return o << '(' <<t1 << ", " <<t2 << ", " <<t3 <<')';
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
#define maxm 1'000'000
typedef long long ll;
typedef long double ld;

set <tuple <int, int, int> > paints;
unordered_map <int, int> paint_cnt;

void split(int x) {
    auto it = paints.lower_bound({x, -1, -1});
    if (it == paints.end()) return;
    auto [b, a, c] = *it;
    if (!(a <= x && x <= b)) return;
    paint_cnt[c]--;
    if (paint_cnt[c] == 0) paint_cnt.erase(c);
    paints.erase(it);
    if (x - 1 >= a) {
        paints.insert({x-1, a, c});
        paint_cnt[c]++;
    }
    if (x <= b) {
        paints.insert({b, x, c});
        paint_cnt[c]++;
    }
}

void solve() {
    int n, m;
    scanf("%d%d", &n, &m);
    for (int i = 0; i < m; i++) {
        int a, b, c;
        scanf("%d%d%d", &a, &b, &c);
        paint_cnt[c]++;
        split(b + 1);
        split(a);
        debug(paints);
        auto it = paints.upper_bound({b, a, inf});
        if (!(it == paints.begin())) {
            it--;
            while (true) {
                auto [b1, a1, c1] = *it;
                debug(a1, b1, c1);
                if (b1 <= b && a <= a1) {
                    it = paints.erase(it);
                    debug("remove", a1, b1, c1);
                    paint_cnt[c1]--;
                    if (paint_cnt[c1] == 0) paint_cnt.erase(c1);
                } else break;
                if (it == paints.begin()) break;
                it--;
            }
        }
        paints.insert({b, a, c});
        debug(paints);
    }
    printf("%ld\n", paint_cnt.size());
    // sort(all(srt));
    // for (auto [c, a, b]: srt) {
    //     paint_cnt[c]++;
    //     auto it = paints.lower_bound({b, a, c});
    //     vector <tuple <int, int, int> > to_rm;
    //     while (true) {
    //         if (paints.size() == 0) break;
    //         if (it == paints.end()) {
    //             it--;
    //             auto [b1, a1, c1] = *it;
    //             if (a <= b1 && a1 <= b) to_rm.push_back({b1, a1, c1});
    //             break;
    //         }
    //         auto [b1, a1, c1] = *it;
    //         if (a <= b1 && a1 <= b) {
    //             to_rm.push_back({b1, a1, c1});
    //         }
    //         else if (a > b1) break;
    //         if (it == paints.begin()) break;
    //         it--;
    //     }
    //     vector <tuple <int, int, int> > to_add;
    //     debug(to_rm);
    //     for (auto i: to_rm) {
    //         auto [b1, a1, c1] = i;
    //         paints.erase(i);
    //         if (b1 > b && a1 < a) {
    //             to_add.push_back({b1, b + 1, c1});
    //             to_add.push_back({a - 1, a1, c1});
    //             paint_cnt[c1]++;
    //         }
    //         else if (b1 > b) to_add.push_back({b1, b + 1, c1});
    //         else if (a1 < a) to_add.push_back({a - 1, a1, c1});
    //         else {
    //             paint_cnt[c1]--;
    //             if (paint_cnt[c1] == 0) paint_cnt.erase(c1);
    //         }
    //     }
    //     debug(to_add);
    //     for (auto i: to_add) paints.insert(i);
    //     paints.insert({b, a, c});
    //     debug(paints);
    // }
    // debug(paint_cnt);
    // debug(paints);
    // printf("%ld\n", paint_cnt.size());
}

signed main() {
    fastio();
    // if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    // if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    while (t--) solve();
}
