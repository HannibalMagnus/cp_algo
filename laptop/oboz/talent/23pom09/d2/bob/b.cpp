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
#define maxn 22
typedef long long ll;

vector <int> g[maxn + 5];

int dp[1 << (maxn + 1)][maxn + 5];
void propagate_dp(int bitmask, int x) {
    for (int i: g[x]) {
        int new_bitmask = bitmask | (1 << (i - 1));
        if (new_bitmask != bitmask)
         dp[new_bitmask][i] = x;
    }
}

signed main() {
    int n, m;
    scanf("%d%d", &n, &m);
    for (int i = 0; i < m; i++) {
        int a, b;
        scanf("%d%d", &a, &b);
        g[a].push_back(b);
    }
    propagate_dp(1, 1);
    for (int i = 2; i < (1 << n); i++)
     for (int j = 1; j <= n; j++)
     if (dp[i][j] > 0)
     propagate_dp(i, j);
    vector <int> res(1, 1);
    int node = -1;
    int bitmask = (1 << n) - 1;
    for (int i = 1; i <= n; i++) {
        for (int j: g[i])
         if (j == 1 && dp[bitmask][i] != 0)
         node = i;
        if (node != -1) break;
    }
    if (node == -1) {
        printf("NIE\n");
        return 0;
    }
    while (bitmask != 0) {
        res.push_back(node);
        int prev_node = dp[bitmask][node];
        bitmask ^= 1 << (node - 1);
        node = prev_node;
    }
    printf("TAK\n");
    reverse(all(res));
    for (int i: res)
     printf("%d ", i);
    printf("\n");
}
