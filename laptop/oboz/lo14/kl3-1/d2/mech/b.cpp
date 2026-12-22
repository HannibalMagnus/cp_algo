#include <iostream>
#include <set>
#include <algorithm>
#include <vector>
#include <queue>
#include <unordered_map>
#include <bitset>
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
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
#endif
#ifdef LOCAL
#define asrt(x) if (!(x)) { cerr << "Assertion failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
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
#define maxn 60
typedef long long ll;
typedef long double ld;

int n, k;
int a[maxn + 5];

namespace equal_a {
    void solve() {
        int i = 1;
        int cnt = 1;
        while (k > 0) {
            if (i > n) i = 0;
            if (a[1] * i == cnt) i++;
            else {
                cout << cnt << " ";
                k--;
            }
            cnt++;
        }
        cout << "\n";
    }
}

namespace small_a {
    const int maxa = 100'000;

    bitset <maxa * maxn + 5> backpack;
    // bitset <30> backpack;

    void solve() {
        backpack[0] = 1;
        for (int i = 1; i <= n; i++) {
            backpack |= backpack << a[i];
        }
        int cnt = 0;
        vector <int> res;
        while (k > 0) {
            cnt++;
            if (!backpack[cnt]) {
                res.push_back(cnt);
                k--;
            }
        }
        for (int i: res) cout << i << " ";
        cout << "\n";
    }
}

namespace small_n {
    set <ll> possible;

    ll decode(int mask) {
        ll res = 0;
        for (int i = 0; i < n; i++) 
         res += a[i + 1] * ((mask >> i) & 1);
        return res;
    }

    void solve() {
        for (int i = 0; i < (1 << n); i++)
         possible.insert(decode(i));
        debug(possible);
        vector <int> res;
        int cnt = 0;
        auto it = possible.begin();
        while (k > 0) {
            debug(cnt, k, *it);
            if (it == possible.end()) {
                res.push_back(cnt);
                k--;
            } else if (*it != cnt) {
                res.push_back(cnt);
                k--;
            } else it++;
            cnt++;
        }
        for (int i: res) cout << i << " ";
        cout << "\n";
    }
}

void solve() {
    cin >> n >> k;
    bool equal_a = true;
    int mx_a = 0;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        mx_a = max(mx_a, a[i]);
        if (a[i]!= a[1]) equal_a = false;
    }
    if (equal_a) equal_a::solve();
    else if (mx_a <= 100'000) small_a::solve();
    else small_n::solve();
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
