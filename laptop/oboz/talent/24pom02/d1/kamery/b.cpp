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
#define decrease(x) x,vector<x>,greater<x>
#define maxn 30
typedef long long ll;
typedef long double ld;

vector <int> g[maxn + 5];
bool lit[maxn + 5];

void flip(int x) {
    lit[x] ^= 1;
    for (int i: g[x]) lit[i] ^= 1;
}

bool check(int bitmask, int n) {
    for (int i = 0; i < n; i++)
     if ((1 << i) & bitmask)
     flip(i + 1);
    bool b = false;
    for (int i = 1; i <= n; i++) b |= lit[i];
    for (int i = 0; i < n; i++)
     if ((1 << i) & bitmask)
     flip(i + 1);
    return !b;
}

void solve() {
    int n;
    cin >> n;
    for (int i = 1; i < n; i++) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    for (int i = 1; i <= n; i++) cin >> lit[i];
    int scr = inf;
    for (int i = 0; i < (1 << n); i++)
     if (check(i, n))
     scr = min(scr, __builtin_popcount(i));
    if (scr > n) cout << "impossible\n";
    else cout << scr << "\n";
}

signed main() {
    fastio();
    int t = 1;
    //scanf("%d", &t);
    while (t--) solve();
}
