#include <bits/stdc++.h>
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
#define red "\x1b[38;2;255;75;75m"
#define blue "\x1b[38;2;75;75;255m"
#define green "\x1b[38;2;75;255;75m"
#define gray "\x1b[38;2;140;140;140m"
#define cyan "\x1b[38;2;75;255;255m"
#define yellow "\x1b[38;2;255;255;75m"
#define violet "\x1b[38;2;155;30;255m"
#define reset "\x1b[0m"
#define bold "\x1b[1m"
#define underline "\x1b[4m"
#define italic "\x1b[3m"
#define strikethrough "\x1b[9m"
#define invert "\x1b[7m"
//#define DEBUG
#ifdef DEBUG
#define fastio()
#define deb(x...) cerr << "[" #x "]: ", [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << reset << "\n"
#define debug(c, x...) cerr << "[" #x "]: " << c, [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << reset << "\n"
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define deb(...)
#define debug(...)
#endif
#ifdef LOCAL
#define asrt(x) if (!(x)) { cerr << red << bold << "Assertion failed: " << reset << italic << #x << reset << " in line " << __LINE__ << endl; exit(1); }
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
#define maxn 16
#define maxm 1'000'000
#define int long long
typedef long double ld;
int popcount(int x) {
    int scr = 0;
    while (x > 0) {
        scr += x & 1;
        x >>= 1;
    }
    return scr;
}

int cnt[maxm + 5][30];

string lines[maxn + 5];

int dp[(1 << maxn) + 5];

int solve_for_mask(int n, int mask) {
    if (dp[mask] > 0) return dp[mask];
    if (popcount(mask) == 1) {
        int ind;
        for (int i = 0; i < n; i++)
         if ((mask >> i) & 1) {
            ind = i;
            break;
        }
        return dp[mask] = lines[ind].size();
    }
    int scr = 0;
    vector <int> used(26);
    debug(yellow, mask);
    for (int j = 0; j < 26; j++) {
        int mn = inf;
        for (int i = 0; i < n; i++)
         if ((mask >> i) & 1) {
            mn = min(mn, cnt[i][j]);
        }
        scr += mn;
        if (mn > 0)
         debug(cyan,char('a' + j), mn);
    }
    int mn = inf;
    int submask = (mask - 1) & mask;
    while (submask > 0) {
        mn = min(mn, solve_for_mask(n, mask - submask) + solve_for_mask(n, submask));
        submask = (submask - 1) & mask;
    }
    debug(green, mn, scr, mask);
    return dp[mask] = mn - scr;
}

void solve() {
    int n;   
    cin >> n;
    int total = 1;
    for (int i = 0; i < n; i++) {
        cin >> lines[i];
        for (char c: lines[i])
         cnt[i][c - 'a']++;
        total += lines[i].size();
    }
    cout << solve_for_mask(n, (1 << n) - 1) + 1 << "\n";
}

signed main() {
    if (maxn + 0 == 0) {
        cerr << ".=============================.\n| WARNING - maxn is undefined |\n'============================='\n";
        cin.get();
    }
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
