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
template<class T>
auto operator<<(ostream& o, const T& x) -> decltype(x.end(), o) {
    o << '{';
    int i = 0;
    for (const auto& e : x) {
        o << (", ") + 2 * !i++ << e;
    }
    return o << '}';
}
//#define DEBUG
#ifdef DEBUG
#define fastio()
#define debug(x...) cerr << "[" #x "]: ", [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << '\n'
#define asrt(x) if (!(x)) { cerr << "Check failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
#define asrt(x)
#endif
#define pii pair<int,int>
#define inf 2'000'000'000
#define llinf 8'000'000'000'000'000'000
#define mod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define eps 0.00000000001
#define all(x) x.begin(),x.end()
#define maxn 20
typedef long long ll;
typedef long double ld;

char field[maxn + 5][maxn + 5];
char field2[maxn + 5][maxn + 5];

void fill(int i, int j, int x, int dir, char c = 'X') {
    for (int k = 0; k < x; k++) field[i + dir * k][j + (1 - dir) * k] = c;
}

bool check(int i, int j, int x, int dir) {
    for (int k = 0; k < x; k++)
     if (field[i + dir * k][j + (1 - dir) * k] == 'X')
     return false;
    return true;
}

void solve() {
    int n, m;
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i++)
     for (int j = 1; j <= n; j++)
     cin >> field[i][j];
    int mx = 0;
    for (int x = 1; x <= n; x++) {
        for (int i = 1; i <= n - x + 1; i++)
         for (int j = 1; j <= n - x + 1; j++) {
            fill(i, j, x, 1);
            for (int i2 = 1; i2 <= n - x + 1; i2++)
             for (int j2 = 1; j2 <= n - x + 1; j2++)
             if (check(i2, j2, x, 1) || check(i2, j2, x, 0)) mx = x; 
            fill (i, j, x, 1);
            fill(i, j, x, 0);
            for (int i2 = 1; i2 <= n - x + 1; i2++)
             for (int j2 = 1; j2 <= n - x + 1; j2++)
             if (check(i2, j2, x, 1) || check(i2, j2, x, 0)) mx = x; 
            fill (i, j, x, 0);
        }
    }
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    // if (maxn + 0 <= 100) cerr << "waring - maxn might be too low\n";
    int t = 1;
    while (t--) solve();
}
