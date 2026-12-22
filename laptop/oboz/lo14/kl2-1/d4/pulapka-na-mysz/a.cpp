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
#define inf 1'000'000'000
#define llinf 8'000'000'000'000'000'000
#define mod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define eps 0.00000000001
#define all(x) x.begin(),x.end()
#define maxn 10'000
typedef long long ll;
typedef long double ld;

const int m = 5;
int strength[maxn + 5];
int type[maxn + 5];
int type_cnt[m + 3];
int dp[maxn + 5][m + 3];
int get_dp(int i, int j) {return (i < 0 || j < 0)? inf : dp[i][j];}
int sum_strength[maxn + 5][m + 3];
int get_sum_strength(int l, int r, int t) {
    if (l <= 0) return inf;
    return sum_strength[r][t] - sum_strength[l - 1][t];
}

void clear_dp(int n) {
    for (int i = 0; i <= n; i++) {
        dp[i][0] = sum_strength[i][0];;
        for (int j = 1; j <= m; j++) dp[i][j] = inf;
    }
}

int solve_on_perm(vector <int> perm, int n) {
    for (int k = 1; k <= m; k++) {
        for (int i = 1; i <= n; i++) {
            int t = perm[k];
            int l = i - type_cnt[t] + 1;
            int a = inf;
            if (l > 0) a = dp[l - 1][perm[k - 1]] + get_sum_strength(l, i, 0) - get_sum_strength(l, i, t);
            int b = dp[i - 1][t] + strength[i];
            dp[i][t] = min(a, b);
            // debug(i, (char)('A' + t - 1), a, b, dp[i][t]);
        }
        // debug();
    }
    // debug(n, (char)('A' + perm[m] - 1), m, perm, dp[n][perm[m]], dp[6][1]);
    return dp[n][perm[m]];
}

void solve() {
    int n, k, q;
    cin >> n >> k >> q;
    string s;
    cin >> s;
    for (int i = 1; i <= n; i++) {
        type[i] = (s[i - 1] == 'S')? 0 : s[i - 1] -'A' + 1;
        type_cnt[type[i]]++;
    }
    for (int i = 1; i <= n; i++) cin >> strength[i];
    for (int i = 1; i <= k; i++) {
        static int x;
        cin >> x;
        type_cnt[type[x]]--;
        type[x] = 0;
        strength[x] = 0;
    }
    string s2;
    cin >> s2;
    if (q != 0)
     for (auto c: s2)
     type_cnt[c - 'A' + 1]++;
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j <= m; j++) sum_strength[i][j] = sum_strength[i - 1][j];
        sum_strength[i][type[i]] += strength[i];
        sum_strength[i][0] += strength[i];
    }
    vector <int> perm;
    for (int i = 1; i <= 5; i++) perm.push_back(i);
    int scr = inf;
    do {
        vector <int> perm2 = {0};
        for (auto &i: perm) perm2.push_back(i);
        clear_dp(n);
        scr = min(scr, solve_on_perm(perm2, n));
    } while(next_permutation(all(perm)));
    // vector <int> perm2 = {0, 5, 2, 3, 4, 1};
    // clear_dp(n);
    // solve_on_perm(perm2, n);
    printf("%d\n", scr);
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //scanf("%d", &t);
    while (t--) solve();
}
