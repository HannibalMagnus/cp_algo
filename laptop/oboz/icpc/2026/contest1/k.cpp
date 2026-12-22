#include <iostream>
#include <algorithm>
#include <vector>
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
#define ntmod 998'244'353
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
inline int popcount(int x) {
    static int scr;
    scr = 0;
    while (x > 0) {
        scr += x & 1;
        x >>= 1;
    }
    return scr;
}

int weight(string s) {
    int scr = 1;
    for (int i = 0; i < (int)s.size() - 1; i++) scr += s[i] != s[i + 1];
    return scr;
}

int sum(string s) {
    int scr = 0;
    for (int i = 0; i < (int)s.size(); i++) scr += s[i] - '0';
    return scr;
}

vector <pii> moves;
int goal;

void easy_solve(string &s, int id) {
    for (int i = 0; i < (int)s.size() - 1; i++) {
        if (goal <= 0) return;
        if (s[i] == '0' && s[i + 1] == '0') {
            s[i] = '1';
            s[i + 1] = '1';
            moves.push_back({i, id});
            goal -= 2;
        }
    }
}

void bad_solve(string &s, int id) {
    for (int i = 0; i < (int)s.size() - 2; i++) {
        if (goal <= 0) return;
        if (s[i] == '0' && s[i + 2] == '0') {
            s[i] = '1';
            s[i + 2] = '1';
            goal -= 2;
            moves.push_back({i, id});
            moves.push_back({i + 1, id});
        }
    }
}

inline void solve() {
    string s;    
    cin >> s;
    int n = s.size() / 3;
    if (weight(s) >= 2 * n) {
        cout << "0\n";
        return;
    }

    string s1, s2;
    for (int i = 0; i < 3 * n - 1; i++) {
        if (i & 1) s2 += (s[i] != s[i + 1])? '1' : '0';
        else s1 += (s[i] != s[i + 1])? '1' : '0';
    }
    int m1 = s1.size(), m2 = s2.size();
    goal = 2 * n - 1 - sum(s1) - sum(s2);
    debug(green, goal);
    debug(green, s1);
    debug(green, s2);
    easy_solve(s1, 0);
    easy_solve(s2, 1);
    if ((goal & 1) && goal > 0) {
        if (s2[0] == '0') {
            s2[0] = '1';
            goal--;
            moves.push_back({-1, 1});
        } else if (s2[m2 - 1] == '0') {
            s2[m2 - 1] = '1';
            goal--;
            moves.push_back({(3 * n - 1) / 2, 0});
        }
    }
    bad_solve(s1, 0);
    bad_solve(s2, 1);
    if (goal > 0) {
        if (s2[0] == '0') {
            s2[0] = '1';
            goal--;
            moves.push_back({-1, 1});
        } else if (s2[m2 - 1] == '0') {
            s2[m2 - 1] = '1';
            goal--;
            moves.push_back({(3 * n - 1) / 2, 0});
        }
    }
    if (goal > 0) if (s2[m2 - 1] == '0') {
        s2[m2 - 1] = '1';
        goal--;
        moves.push_back({(3 * n - 1) / 2, 0});
    }
    cout << moves.size() << "\n";
    for (auto [i, id]: moves) {
        cout << 2 * (i + 1) + id << " ";
    }
    cout << "\n";
}

signed main() {
    // asrt(maxn + 0 != 0);
    // if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
