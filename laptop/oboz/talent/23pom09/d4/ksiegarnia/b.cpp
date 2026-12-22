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
#define maxn 1'000
typedef long long ll;
typedef long double ld;

ll sum[maxn + 5];
ll get_sum(int l, int r) {return sum[r] - sum[l - 1];};
ll dp[maxn + 5][maxn + 5];

void solve() {
    ll n, k;
    scanf("%lld%lld", &n, &k);
    for (int i = 1; i <= n; i++) {
        scanf("%lld", &sum[i]);
        if (sum[i] == 2)
         sum[i] = -1;
    }
    for (int i = 1; i <= n; i++) {
        ll temp;
        scanf("%lld", &temp);
        sum[i] *= temp;
        sum[i] += sum[i - 1];
    }
    for (int j = 0; j <= n; j++) 
     for (int i = 1; i + j <= n; i++) {
        dp[i][j+i] = dp[i + 1][j+i] + dp[i][j+i - 1] - dp[i + 1][j+i - 1] + (get_sum(i, j+i) == k);
        // debug(i, i+j, dp[i][i+j], get_sum(i,i+j));
    }
    int q;
    scanf("%d", &q);
    while (q--) {
        int l, r;
        scanf("%d%d", &l, &r);
        // ll scr = 0;
        // for (int i = l; i <= r; i++)
        //  for (int j = i; j <= r; j++)
        //  if (get_sum(i, j) == k)
        //  scr++;
        printf("%lld\n", dp[l][r]);
    }
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    int t = 1;
    while (t--) solve();
}
