#include <iostream>
#include <cmath>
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
#define maxn
typedef long long ll;
typedef long double ld;

bool good(int m, int n) {
    return sqrtl(2) < (ld)m/n && (ld)m/n < sqrtl(2) + 0.5;
}

bool good(int m, int n, int l, int k) {
    return abs(sqrtl(2) - (ld)l/k) < (ld)m/n-sqrtl(2);
}

vector <pii> get_all_l_k(int m, int n) {
    vector <pii> res;
    for (int l = 1; l < m; l++) 
     for (int k = 1; k < n; k++)
     if (good(m, n, l, k))
     res.push_back({l, k});
    return res;
}

void solve() {
    // int a = 10, b = 7;
    // debug(good(a, b), good(a, b, a / 2, b / 2 + 1), a / 2, b / 2 + 1);
    int maxm;
    cout << "What's the max value of m?\n";
    cin >> maxm;
    if (maxm == 0) maxm = inf;
    cout << "0: get all cases | 1: test a scheme\n";
    int type;
    cin >> type;
    if (type == 0) {
        for (int m = 2; m <= maxm; m+=2)
         for (int n = 1; n < m; n++)
         if (good(m, n)) {
            cout << "   m = " << m << " | n = " << n << "\n";
            cout << get_all_l_k(m, n) << "\n";
        }
    } else if (type == 1) {
        // int md, nd;
        // cout << "Input form:\n";
        // cin >> md >> nd;
        bool break_on_failed = false;
        cout << "Break on failed? [0/1]\n";
        cin >> break_on_failed;
        int i = 1;
        for (int m = 2; m <= maxm; m+=2)
         for (int n = 1; n < m; n++) 
         if (good(m, n)) {
            // debug(m, n);
            if (good(m, n, m / 2, n / 2 + 1))
             cout << "\rTest " << i++ << " OK";
            else {
                cout << "\nTest " << i << " FAILED\n"
                << "m = " << m << " n = " << n << "\n";
                if (break_on_failed) {
                    m = maxm + 1;
                    break;
                }
            }
        }
        cout << "\n";
    }
}

signed main() {
    //fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
