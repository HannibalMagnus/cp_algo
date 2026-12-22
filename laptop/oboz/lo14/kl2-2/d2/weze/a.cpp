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
#define maxn (1<<20)
typedef long long ll;
typedef long double ld;

string anger;
int sos1[maxn + 5];
int sos0[maxn + 5];

int to_int(string &s) {
    int res = 0;
    for (auto c: s) res = 2 * res + c - '0';
    return res;
}

void make_sos(int l) {
    for (int i = 0; i < (1 << l); i++) sos0[i] = sos1[i] = anger[i] - '0';
    for (int i = 0; i < l; i++)
     for (int mask = 0; mask < (1 << l); mask++) {
        if ((mask & (1 << i)) > 0)
         sos1[mask] += sos1[mask ^ (1 << i)];
        else
         sos0[mask] += sos0[mask ^ (1 << i)];
    }
    for (int i = 0; i < (1 << l); i++) debug(i, sos0[i], sos1[i]);
}

void solve0(string s) {
    int q = 0, res = 0;
    for (auto c: s) q += c == '0';
    for (int i = 0; i < (1 << q); i++) {
        string sn2 = s;
        int i2 = i;
        debug(sn2);
        int b = 0;
        for (auto &c: sn2)
         if (c == '0') {
            c = (i2 & 1) + '0';
            i2 >>= 1;
            if (c == '1') b ^= 1;
        }
        for (auto &c: sn2) 
         if (c == '?')
         c = '0';
        debug(sn2, to_int(sn2), sos0[to_int(sn2)]);
        if (b == 0)
         res += sos0[to_int(sn2)];
        else
         res -= sos0[to_int(sn2)];
    }
    cout << res << "\n";
}

void solve1(string s) {
    int q = 0, res = 0;
    for (auto c: s) q += c == '1';
    for (int i = 0; i < (1 << q); i++) {
        string sn2 = s;
        int i2 = i;
        debug(sn2);
        int b = 0;
        for (auto &c: sn2)
         if (c == '1') {
            c = (i2 & 1) + '0';
            i2 >>= 1;
            if (c == '0') b ^= 1;
        }
        for (auto &c: sn2) 
         if (c == '?')
         c = '1';
        debug(sn2, to_int(sn2), sos1[to_int(sn2)]);
        if (b == 0)
         res += sos1[to_int(sn2)];
        else
         res -= sos1[to_int(sn2)];
    }
    cout << res << "\n";
}

void solveq(string s) {
    int q = 0, res = 0;
    for (auto c: s) q += c == '?';
    for (int i = 0; i < (1 << q); i++) {
        string sn2 = s;
        int i2 = i;
        debug(sn2);
        for (auto &c: sn2)
         if (c == '?') {
            c = (i2 & 1) + '0';
            i2 >>= 1;
        }
        debug(sn2, to_int(sn2));
        res += anger[to_int(sn2)] - '0';
    }
    cout << res << "\n";
}

void solve() {
    int l, q;
    cin >> l >> q;
    cin >> anger;
    make_sos(l);
    while (q--) {
        string s;
        cin >> s;
        int z = 0, o = 0, m = 0;
        for (auto c: s)
         switch (c) {
            case '0': z++; break;
            case '1': o++; break;
            case '?': m++; break;
        }
        if (m <= z && m <= o) solveq(s);
        else if (o <= z) solve1(s);
        else solve0(s);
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
