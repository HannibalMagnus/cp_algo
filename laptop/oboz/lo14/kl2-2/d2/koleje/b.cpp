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
#define maxn 100'000
#define maxq 200'000
typedef long long ll;
typedef long double ld;
typedef pair<ll,ll> pll;

vector <pii> finances[maxn + 5];

inline int half_bs(int t, int a) {
    int l = 0, r = finances[a].size() - 1;
    while (l < r) {
        int mid = (l + r + 1) / 2;
        if (finances[a][mid].first <= t) l = mid;
        else r = mid - 1;
    }
    return finances[a][l].second;
}

inline int bs(int a, int b, int c, int t, int q) {
    debug(finances[a], finances[b]);
    int l = t, r = q;
    c += half_bs(t - 1, a) + half_bs(t - 1, b);
    while (l < r) {
        int mid = (l + r) / 2;
        if (half_bs(mid, a) + half_bs(mid, b) >= c) r = mid;
        else l = mid + 1;
    }
    return l;
}

vector <int> res[maxq + 5];
vector <tuple <int, int, int, int> > queries;

// inline void solve_n2(int n, int q) {
//     assert(n == 2);
//     priority_queue <decrease(pll)> pq;
//     ll budget = 0;
//     int ind = 1;
//     for (int i = 1; i <= q; i++) {
//         int t;
//         cin >> t;
//         if (t == 0) {
//             static int a, c;
//             cin >> a >> c;
//             budget += c;
//             vector <int> scr;
//             while (!pq.empty() && budget >= pq.top().first) {
//                 scr.push_back(pq.top().second);
//                 pq.pop();
//             }
//             cout << scr.size() << " ";
//             for (auto x: scr) cout << x << " ";
//             cout << "\n" << flush;
//         } else {
//             static ll a, b, c;
//             cin >> a >> b >> c;
//             pq.push({c + budget, ind++});
//         }
//     }
// }

inline void solve(int n, int q) {
    // cout << "KAPITULACJA!\n" << flush;
    for (int i = 1; i <= n; i++) finances[i].push_back({0, 0});
    int q2 = 1;
    for (int i = 1; i <= q; i++) {
        static int t;
        cin >> t;
        if (t == 0) {
            static int a, c;
            cin >> a >> c;
            finances[a].push_back({q2++, c});
            finances[a].back().second += finances[a][finances[a].size() - 2].second;
        } else {
            static int a, b, c;
            cin >> a >> b >> c;
            queries.push_back({a, b, c, q2});
        }
    }
    for (int i = 1; i <= n; i++) finances[i].push_back({q, inf});
    for (int i = 0; i < (int)queries.size(); i++) {
        auto [a, b, c, t] = queries[i];
        res[bs(a, b, c, t, q2)].push_back(i + 1);
    }
    for (int i = 1; i < q2; i++) {
        sort(all(res[i]));
        cout << res[i].size() << " ";
        for (auto j: res[i]) cout << j << " ";
        cout << "\n" << flush;
    }
}

signed main() {
    fastio();
    int n, q;
    cin >> n >> q;
    // if (n == 2) solve_n2(n, q);
    /*else*/ solve(n, q);
}
