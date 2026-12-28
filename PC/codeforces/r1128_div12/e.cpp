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
#define violet "\x1b[38;2;190;100;255m"
#define orange "\x1b[38;2;255;180;50m"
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
#define maxn
#define int long long
typedef long long ll;
typedef long double ld;
int popcount(int x) {
    int scr = 0;
    while (x > 0) {
        scr += x & 1;
        x >>= 1;
    }
    return scr;
}

void solve() {
    int n, k;
    cin >> n >> k;
    string s;
    cin >> s;
    int mx = 0;
    int cnt = 0;
    for (char c: s) {
        if (c == '(') cnt++;
        else {
            mx = max(mx, cnt);
            cnt = 0;
        }
    }
    if (k * 2 == n) {
        cout << n / 2 << "\n";
        return;
    }
    if (k == 0) {
        cout << mx << "\n";
        return;
    }
    int ind = 0;
    int cost = 0;
    for (int i = 0; i < n; i++) {
        if (s[i] == ')') cost++;
        else {
            ind++;
            mx = max(mx, ind + k - cost);
        }
        if (cost > k) break;
    }
    if (mx > n / 2) mx = n / 2;
    int cnt1 = 0, cnt2 = 0;
    int tail = -1;
    for (int i = 0; i < n; i++) {
        while (cnt2 <= k && tail < n - 1)  {
            tail++;
            if (s[tail] == '(') cnt1++;
            else cnt2++;
            debug(cyan, tail, cnt1, cnt2);
            mx = max(mx, cnt1 - cnt2);
        }
        debug(yellow, i, tail, cnt1, cnt2);
        // mx = max(mx, cnt1);
        if (s[i] == '(') cnt1--;
        else cnt2--;
    }
    cout << mx << "\n";
}

signed main() {
    // asrt(maxn + 0 != 0);
    // if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    cin >> t;
    while (t--) solve();
}
