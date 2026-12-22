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
#define maxn 200'000
typedef long long ll;
typedef long double ld;

int gcd(int a, int b) {return (b == 0)? a: gcd(b, a%b); }

int p[maxn + 5];

bool visited[maxn + 5];
int cycle_size(int v) {
    if (visited[v] == 1) return 0;
    visited[v] = 1;
    return cycle_size(p[v]) + 1;
}

// how many cycles of length i
ll cycle_count[maxn + 5];

// how many cycles have length divisible by div
int divisible_by(int div, int n) {
    int scr = 0;
    for (int i = div; i <= n; i += div) scr += cycle_count[i];
    return scr;
}

// unique lengths of all cycles
vector <int> lengths;

ll pow(ll a, ll b) { return (b == 0) ? 1 : (b & 1) ? (a * pow(a, b - 1)) % 1000 : pow((a * a) % 1000, b >> 1);}

void solve() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> p[i];
    int bigger_cycles = 0;
    for (int i = 1; i <= n; i++) {
        int x = cycle_size(i);
        debug(i, x);
        if (x == 0) continue;
        if (x % 2 == 0) {
            cout << "0\n";
            return;
        }
        if (cycle_count[x] == 0) lengths.push_back(x);
        cycle_count[x]++;
        bigger_cycles++;
    }
    ll exponent = 0;
    debug(lengths);
    for (auto i: lengths) {
        debug(cycle_count[i], i);
        exponent += cycle_count[i] * (i - 1) / 2;
        for (auto j: lengths) {
            if (i == j) exponent += cycle_count[i] * (cycle_count[i] - 1) / 2 * i;
            else if (i < j) exponent += cycle_count[i] * cycle_count[j] * gcd(i, j);
        }
    }
    cout << pow(2, exponent) << "\n";
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
