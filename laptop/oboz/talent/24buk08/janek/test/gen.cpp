#include <iostream>
#include <random>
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
#define maxn
typedef long long ll;
typedef long double ld;

int random(int a, int b) {return rand() % (b - a + 1) + a;}

signed main(int argc, char **argv) {
    if (argc >= 2) srand(atoi(argv[1]));
    int n = random(1, 3), m = random(1, 3);
    cout << n << ' ' << m << '\n';
    string a;
    for(int i = 1; i <= m; i++) {
        char z = random('a', 'd');
        a += z;
    }
    // cout << a << '\n';
    for(int i = 1; i < n; i++) {
        string b = "";
        for(int j = 1; j <= m; j++) {
             char z = random('a', 'd');
             b += z;
        }
        cout << b << ' ';
        string c = "";
        for(int j = 1; j <= m; j++) {
            c += '0';
        }
        vector<int> cnt(26, 0);
        for(int j = 0; j < m; j++) {
            if(a[j] == b[j]) {
                c[j] = 'G';
            }
            else {
                cnt[a[j] - 'a']++;
            }
        }
        for(int j = 0; j < m; j++) {
            if(a[j] != b[j]) {
                if(cnt[b[j] - 'a'] > 0) {
                    cnt[b[j] - 'a']--;
                    c[j] = 'Y';
                }
                else {
                    c[j] = 'B';
                }
            }
        }
        cout << c << '\n';
    }
    return 0;
}
