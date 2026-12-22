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

ll needed[maxq + 5];
pair <int, int> nodes[maxq + 5];
pair <ll, ll> stored[maxq + 5];
ll suplied[maxn + 5];
set <pll> pq[maxn + 5];

vector <int> query(int v) {
    vector <int> res;
    while (!pq[v].empty() && (*pq[v].begin()).first <= suplied[v]) {
        int x = (*pq[v].begin()).second;
        pq[v].erase(pq[v].begin());
        auto [a, b] = nodes[x];
        int surplus = suplied[a] + suplied[b] - needed[x];
        if (v == a)
         pq[b].erase(pq[b].lower_bound({stored[x].second, x}));
        else
         pq[a].erase(pq[a].lower_bound({stored[x].first, x}));
        if (surplus >= 0) 
         res.push_back(x);
        else {
            surplus *= -1;
            ll vala = suplied[a] + (surplus + 1) / 2;
            pq[a].insert({vala, x});
            ll valb = suplied[b] + (surplus + 1) / 2;
            pq[b].insert({valb, x});
            stored[x] = {vala, valb};
        }
    }
    return res;
}

void update(int a, int b, int c, int id) {
    needed[id] = suplied[a] + suplied[b] + c;
    nodes[id] = {a, b};
    ll vala = suplied[a] + (c + 1) / 2;
    pq[a].insert({vala, id});
    ll valb = suplied[b] + (c + 1) / 2;
    pq[b].insert({valb, id});
    stored[id] = {vala, valb};
}

void solve() {
    int n, q;
    cin >> n >> q;
    int id = 1;
    while (q--) {
        int t;
        cin >> t;
        if (t == 0) {
            int a, c;
            cin >> a >> c;
            suplied[a] += c;
            auto v = query(a);
            sort(all(v)); //================================================================================================
            cout << v.size() << " ";
            for (auto i: v) cout << i << " ";
            cout << "\n" << flush;
        } else {
            int a, b, c;
            cin >> a >> b >> c;
            update(a, b, c, id++);
        }
    }
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
