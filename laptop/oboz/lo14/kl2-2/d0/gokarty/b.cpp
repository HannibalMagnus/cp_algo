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
#define inf 2'000'000'000
#define llinf 8'000'000'000'000'000'000
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define eps 0.00000000001
#define all(x) x.begin(),x.end()
#define rev(x) x.rbegin(),x.rend()
#define decrease(x) x,vector<x>,greater<x>
#define bits(x) ((x==0)?0:32-__builtin_clz(x))
#define maxn 500'000
typedef long long ll;
typedef long double ld;

vector <int> bsort1[maxn + 5];
vector <int> bsort2[maxn + 5];

void solve(int n, int m, int add = 0) {
    debug(n, m, add);
    if (n == 1) {// n=1 end case
        cout << add << " " << m << "\n";
    } else if ((1 << bits(n)) == n * 2) {// n=2^k end case
        int mod = 1 << bits(n - 1);
        debug(mod);
        vector <pii> v1, v2;
        for (int i = 0; i < n; i++) v1.push_back({i % mod, i});
        for (int i = m; i < m + n; i++) v2.push_back({i % mod, i});
        sort(all(v1));
        sort(all(v2));
        for (int i = 0; i < n; i++) {
            if ((v1[i].second & v2[i].second) != v1[i].second) cerr << "Carthago servanda est!\n";
            cout << v1[i].second + add << " " << v2[i].second << "\n";
        }
    } else {
        int mod = 1 << (bits(n - 1) - 1);
        if ((m & mod) > 0) {// carving from the left
            solve(n - mod, m, add + mod);
            solve(mod, m + n - mod, add);
        } else {
            solve(n - mod, m + mod, add + mod);
            solve(mod, m, add);
        }
    }
}

signed main() {
    int n, m;
    cin >> n >> m;
    solve(n, m);
}
