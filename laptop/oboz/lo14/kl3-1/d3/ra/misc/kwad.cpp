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

void add(pii &a, pii b) {
    a.first += b.first;
    a.second += b.second;
}

void sub(pii &a, pii b) {
    a.first -= b.first;
    a.second -= b.second;
}

int arr[200][200];

void convert(string s, int a) {
    vector <int> v(s.size());
    iota(all(v), 0);
    for (int i = 0; i < a; i++)
     for (int j = 0; j < v.size(); j++)
     arr[i][j] = -1;
    pii pos = {0, 0};
    pii d = {-1, 1};
    for (int i: v) {
        auto [x, y] = pos;
        arr[x][y] = i;
        add(pos, d);
        if (pos.first < 0) {
            pos.first = 0;
            d = {1, -1};
        }
        if (pos.first >= a) {
            pos.first = a - 1;
            pos.second += 2;
            d = {-1, 1};
        }
        if (pos.second < 0) {
            pos.second = 0;
            d = {-1, 1};
        }
    }
    vector <int> order;
    for (int i = 0; i < a; i++)
     for (int j = 0; j < v.size(); j++)
     if (arr[i][j] != -1)
     order.push_back(arr[i][j]);
    string s2;
    s2.resize(s.size());
    for (int i = 0; i < s.size(); i++)
     s2[i] = s[order[i]];
    cout << s2 << "\n\n";
}

void solve() {
    string s;
    getline(cin, s);
    int n = s.length();
    for (int i = 1; i < 100; i++) convert(s, i);
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
