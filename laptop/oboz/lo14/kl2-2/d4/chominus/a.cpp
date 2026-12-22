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
typedef long long ll;
typedef long double ld;

const int base = 30;
pair <ll, ll> jump_pointer[maxn + 5][base + 5]; // day|cost

void make_pointers(int n) {
    for (int b = 1; b <= base; b++)
     for (int i = 0; i < n; i++) {
        auto [j1, j2] = jump_pointer[i][b - 1];
        jump_pointer[i][b] = jump_pointer[j1][b - 1];
        jump_pointer[i][b].second += j2;
        if (jump_pointer[i][b].second > llinf) jump_pointer[i][b].second = llinf;
    }
}

void preset_pointers(int n, int k, int s) {
    for (int i = 0; i < n; i++) {
        if (i >= n - k) jump_pointer[i][0] = {0, n - i};
        else jump_pointer[i][0] = {(i + s) % n, s};
    }
}

int scr(int a, int x, int n, int k) {
    ll time = 0;
    int day;
    auto jump = [&](int i) {
        time += jump_pointer[day][i].second;
        day = jump_pointer[day][i].first;
    };
    if (a > x) day = (n - ((a - x) % n) % n);
    else day = (x - a) % n;
    for (int i = base; i >= 0; i--) 
     if (a - time > jump_pointer[day][i].second)
     jump(i);
    jump(0);
    if (day >= n - k) jump(0);
    return time - a;
}

void solve() {
    int n, k, x, s, q;
    cin >> n >> k >> x >> s >> q;
    preset_pointers(n, k, s);
    make_pointers(n);
    while (q--) {
        int a;
        cin >> a;
        cout << scr(a, x, n, k) << "\n";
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
