#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>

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
#define check(x) if (!(x)) { cerr << "Check failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
#define check(x)
#endif
#define pii pair<int,int>
#define inf 2'000'000'000
#define mod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define all(x) x.begin(),x.end()
#define maxn
typedef long long ll;

void temp_solve(int n, int k) {
    while (k > 0) {
        int x = 0;
        while (x * (x + 1) / 2 <= k) x++;
        if (x == 1) break;
        n -= x;
        k -= x * (x - 1) / 2;
        for (int i = 1; i < x; i++) printf("-1 ");
        if (n >= 0)
         printf("31 ");
    }
    while (n --> 0) printf("31 ");
}

void solve(int n, int k) {
    int l = 0;
    while (l * (l + 1) / 2 < k) l++;
    temp_solve(l, l * (l + 1) / 2 - k);
    for (int i = l + 1; i <= n; i++) printf("-1000 ");
    printf("\n");
}

signed main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        int n, k;
        scanf("%d%d", &n, &k);
        solve(n, k);
    }
}
