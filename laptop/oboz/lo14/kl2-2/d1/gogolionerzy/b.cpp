#include <iostream>
#include <cmath>
#include <algorithm>
#include <vector>
#include <queue>
#include <unordered_map>
#include <assert.h>
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/trie_policy.hpp>
//using namespace __gnu_pbdsa#include <iostream>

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
#define maxn
typedef long long ll;
typedef long double ld;

template <class T>
vector<T> operator+(vector<T> a, vector<T> b) {
    if (a.size() < b.size()) swap(a, b);
    for (int i = 0; i < b.size(); i++)
     a[i] += b[i];
    return a;
}

vector <ll> operator*(vector <ll> a, int b) {
    for (int i = 0; i < (int)a.size(); i++) a[i] *= b;
    for (int i = 0; i < (int)a.size() - 1; i++)
     if (a[i] > inf) {
        a[i + 1] += a[i] / inf;
        a[i] %= inf;
    }
    if (a.back() > inf) {
        a.push_back(a.back() / inf);
        a[a.size() - 2] %= inf;
    }
    return a;
}

void operator*=(vector <ll> &a, int b) {
    a = a * b;
}

int pow(int a, int b) {return (b == 0)? 1 : a * pow(a, b - 1);}

bool is_div(string &s, int d) {
    int rem = 0;
    for (char c: s) {
        rem *= 10;
        rem += c - '0';
        rem %= d;
    }
    return rem == 0;
}

void q1(string s) {
    int ind;
    for (int i = 0; i < (int)s.size(); i++)
     if (s[i] == '?') {
        ind = i;
        break;
    }
    int sum = 0;
    for (auto c: s)
     if (c != '?')
     sum += c - '0';
    sum %= 9;
    if (sum > 0) {
        cout << 9 - sum << "\n";
        return;
    }
    if (s.size() == 8) {
        cout << ((ind >= 6)? "0\n" : "9\n");
        return;
    }
    if (s.size() == 9) {
        cout << ((ind >= 3)? "0\n" : "9\n");
        return;
    }
    if (s.size() == 10) {
        cout << "0\n";
        return;
    }
    s[ind] = 0;
    for (int i: {2, 3, 5, 7, 11})
     if (!is_div(s, i)) {
        cout << "9\n";
        return;
    }
}

void solve() {
    string s;
    cin >> s;
    int q = 0;
    for (auto c: s) q += c=='?';
    if (q == 1) {
        q1(s);
        return;
    }
    ld length = 1;
    int n = 0;
    while (length + 0.1 < s.length()) length += log(++n) / log(10);
    debug(n, length);
    if (n > 300) {
        for (auto c: s)
         if (c == '?')
         cout << 0;
        cout << "\n";
        return;
    }
    vector <ll> v = {1};
    s = {rev(s)};
    for (int i = 1; i <= n; i++) v *= i;
    string res;
    for (int i = 0; i < (int)s.size(); i++) 
     if (s[i] == '?')
     res += '0' + (v[i / 9] / pow(10, i % 9)) % 10;
    res = {rev(res)};
    cout << res << "\n";
}

signed main() {
    fastio();
    int t = 1;
    cin >> t;
    while (t--) solve();
}
