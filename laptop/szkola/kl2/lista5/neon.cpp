#include <iostream>
#include <set>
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
#define maxn 100'000
#define maxm 100'000
typedef long long ll;
typedef long double ld;

int word[maxn + 5];
int arr[maxm + 5];
unordered_map <int, int> pos;
set <pair <int, int> > intervals;

void solve() {
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        scanf("%d", &word[i]);
        pos[word[i]] = i + 1;
    }
    debug(pos);
    int m;
    scanf("%d", &m);
    for (int i = 1; i <= m; i++) {
        scanf("%d", &arr[i]);
        arr[i] = pos[arr[i]];
    }
    int prev = arr[1];
    int start = 1;
    int scr = 0;
    for (int i = 2; i <= m; i++) {
        if (prev != arr[i] - 1) {
            intervals.insert({i - 1, start});
            if (i - start == n) scr++;
            start = i;
        }
        prev = arr[i];
    }
    intervals.insert({m, start});
    if (m - start + 1 == n) scr++;
    intervals.insert({m + 1, m + 1});
    debug(intervals);
    int q;
    scanf("%d", &q);
    while (q--) {
        int a, b;
        scanf("%d%d", &a, &b);
        auto split = [&](int x) {
            auto it = intervals.lower_bound({x, -1});
            auto [b1, a1] = *it;
            debug(b1, a1);
            intervals.erase(it);
            if (b1 - a1 + 1 == n && x != a1) scr--;
            intervals.insert({b1, x});
            if (a1 <= x - 1) intervals.insert({x - 1, a1});
        };
        arr[a] = pos[b];
        debug(intervals);
        split(a);
        debug(intervals);
        split(a + 1);
        debug(intervals);
        if (arr[a] == arr[a - 1] + 1) {
            auto it = intervals.lower_bound({a - 1, -1});
            debug(*it);
            intervals.insert({a, it->second});
            if (a - it->second + 1 == n) scr++;
            intervals.erase(it);
        }
        if (arr[a] == arr[a + 1] - 1) {
            auto it1 = intervals.lower_bound({a, -1});
            auto it2 = intervals.lower_bound({a + 1, -1});
            debug(*it1, *it2);
            intervals.insert({it2->first, it1->second});
            if (it2->first - it1->second + 1 == n) scr++;
            intervals.erase(it1);
            intervals.erase(it2);
        }
        printf("%d\n", scr);
    }
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    while (t--) solve();
}
