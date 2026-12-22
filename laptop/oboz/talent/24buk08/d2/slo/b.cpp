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
#define maxn 4
typedef long long ll;
typedef long double ld;

bool banned[maxn + 5][30];
char green[maxn + 5];
int mn[30];
int mx[30];
vector <int> tmp(30);

vector <string> all_words(int n) {
    if (n == 0) return {""};
    auto v = all_words(n - 1);
    vector <string> res;
    for (int i = 0; i < 26; i++)
     for (string s: v)
     res.push_back(s + (char)(i + 'a'));
    return res;
}

string find(int n) {
    auto v = all_words(n);
    debug(v.size());
    for (string s: v) {
        bool b = true;
        for (int i = 0; i < n; i++) if ((green[i] != s[i] - 'a' + 1 && green[i] != 0) || banned[i][s[i] - 'a' + 1]) b = false;
        if (!b) continue;
        for (int i = 0; i < 30; i++) tmp[i] = 0;
        for (char c: s) tmp[c - 'a' + 1]++;
        for (int i = 0; i < 30; i++) b &= (tmp[i] >= mn[i]) && (tmp[i] <= mx[i]);
        if (!b) continue;
        return s;
    }
    return "CARTHAGO!";
}

void solve() {
    for (int i = 0; i < 30; i++) {
        mn[i] = 0;
        mx[i] = inf;
    }
    int q, n;
    cin >> q >> n;
    for (int i = 0; i < n; i++) green[i] = 0;
    for (int i = 1; i < q; i++) {
        string a, b;
        cin >> a >> b;
        for (int j = 0; j < 30; j++) tmp[j] = 0;
        for (int j = 0; j < n; j++) {
            int letter = a[j] - 'a' + 1;
            if (b[j] == 'G') green[j] = letter;
            if (b[j] == 'Y') banned[j][letter] = true;;
            if (b[j] == 'G' || b[j] == 'Y') tmp[letter]++;
            else tmp[letter] += n + 1;
        }
        for (int j = 0; j < 30; j++) {
            if (tmp[j] > n) mx[j] = mn[j] = tmp[j] % (n + 1);
            else mn[j] = max(mn[j], tmp[j]);
        }
    }
    cout << find(n) << "\n";
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
