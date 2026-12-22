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
#define maxn 100
typedef long long ll;
typedef long double ld;

int random(int a, int b) {return rand() % (b - a + 1) + a;}

int arr[maxn + 5][maxn + 5];

void go(int i, int j, int n, int m) {
    arr[i][j] = 0;
    if (i == n && j == m) return;
    else if (i == n) go(i, j + 1, n, m);
    else if (j == m) go(i + 1, j, n, m);
    else if (random(0, 1)) go(i + 1, j, n, m);
    else go(i, j + 1, n, m);
}

signed main(int argc, char **argv) {
    if (argc >= 2) srand(atoi(argv[1]));
    int n = random(2, 10);
    int m = random(2, 10);
    cout << n << " " << m << "\n";
    for (int i = 1; i <= n; i++)
     for (int j = 1; j <= m; j++)
     arr[i][j] = random(0, 1);
    int paths = random(1, 3);
    while(paths--) go(1, 1, n, m);
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) cout << arr[i][j] << " ";
        cout << "\n";
    }

    int q = random(1, n * m);
    cout << q << "\n";
    while (q--) {
        int a = random(1, n);
        int b = random(1, m);
        while ((a == n && b == m) || (a == 1 && b == 1)) {
            a = random(1, n);
            b = random(1, m);
        }
        cout << a << " " << b << "\n";
    }
    return 0;
}
