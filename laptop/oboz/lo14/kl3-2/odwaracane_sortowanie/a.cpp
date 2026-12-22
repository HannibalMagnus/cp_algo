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
#define maxn 300'000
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

int arr[maxn + 5];
vector <pii> reversed;

void cleanup(int n) {
    vector <tuple <int, int, int, int> > intervals;
    intervals.push_back({1, n, 1, n});
    auto split = [](pii p, int s) {
        auto [r, l] = p;
        // asrt(l <= s);
        pii left = {-1, -1};
        if (s >= l) left = {s, l};
        pii right = {-1, -1};
        if (r > s) right = {r, s + 1};
        return make_pair(left, right);
    };
    vector <tuple <int, int, int, int> > left;
    vector <pii> pre_middle;
    vector <tuple <int, int, int, int> > right;
    for (auto [l, r]: reversed) {
        for (auto [l2, r2, l3, r3]: intervals) {
            if (r2 < l) left.push_back({l2, r2, l3, r3});
            else if (l2 > r) right.push_back({l2, r2, l3, r3});
            else if (l <= l2 && r2 <= r) pre_middle.push_back({l3, r3});
            else {
                if (l2 < l) {
                    // left.push_back({l2, l - 1});
                    l2 = l;
                }
                if (r2 > r) {
                    // right.push_back({r + 1, r2});
                    r2 = r;
                }
                pre_middle.push_back({l, r});
            }
        }
    }
    intervals.clear();
    pre_middle = {rev(pre_middle)};
    for (auto p: left) intervals.push_back(p);
    // for (auto [l, r]: pre_middle) intervals.push_back({r, l});
}

void solve() {
    
}

signed main() {
    if (maxn + 0 == 0) {
        cerr << ".=============================.\n| WARNING - maxn is undefined |\n'============================='\n";
        exit(1);
    }
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
