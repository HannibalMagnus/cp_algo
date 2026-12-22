#include <iostream>
#include <numeric>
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

bool check(int l, int mid) {
    int n = mid - l + 1;
    vector <int> vl(n), vr(n);
    iota(all(vl), l);
    iota(all(vr), mid + 1);
    cout << "? " << n << " ";
    for (int i: vl) cout << i << " ";
    for (int i: vr) cout << i << " ";
    cout << endl;
    int b;
    cin >> b;
    return b > 0;
}

int bs(int n) {
    int l = 0, r = n - 1;
    while (l < r) {
        int mid = (l + r) / 2;
        asrt(mid - l + 1 == r - mid);
        if (check(l, mid)) r = mid;
        else l = mid + 1;
    }
    return l;
}

void solve_t2(int k) {
    int n = (1 << k);
    int x = bs(n);
    if (k == 1) {
        cout << "! 1 " << x << endl;
        return;
    }
    bool heavy = false;
    for (int d: {1, 2}) {
        cout << "? 1 " << x << " " << (x ^ d) << endl;
        int temp;
        cin >> temp;
        heavy |= temp == 0;
    }
    if (heavy) cout << "! " << n - 1 << " " << x << endl;
    else cout << "! " << 1 << " " << x << endl;
    exit(0);
}

void solve() {
    int t, k;
    cin >> t >> k;
    if (t == 2) solve_t2(k);
    int n = (1 << k);
    vector <int> res;
    int weight = 0;
    int ind;
    for (int i = 1; i < n; i++) {
        int temp;
        cout << "? 1 0 " << i << endl;
        cin >> temp;
        res.push_back(temp);
        weight += temp;
        if (temp != 0) ind = i;
    }
    if (weight < 0) cout << "! " << -weight << " " << ind << endl;
    else cout << "! " << n - weight << " 0" << endl;
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
