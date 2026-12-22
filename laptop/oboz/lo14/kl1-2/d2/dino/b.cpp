#include <iostream>
#include <vector>
#include <set>
#include <assert.h>
typedef long long ll;

using namespace std;

// dp[i][j] - agresja między przodkami i, j
// dp[i][j] - dp[o[i]][j] + dp[i][o[j]] - dp[o[i]][o[j]] + T[i][j]
ll dp[2137][2137];
void print_dp(ll n, ll m) {
    for (ll i = 1; i <= n; i++) {
        cerr << i << ": ";
        for (ll j = 1; j <= m; j++) cerr << dp[i][j] << " ";
        cerr << "\n";
    }
}

ll father[2][2137];
vector <ll> sons[2][2137];

ll pre_count;
ll pre[2][2137];
void set_pre(ll type, ll x = 1) {
    if (x == 1) pre_count = 1;
    pre[type][pre_count] = x;
    pre_count++;
    for (auto i: sons[type][x]) {
        set_pre(type, i);
    }
}

ll hostilities[2137][2137];

void set_dp(ll i, ll j) {
    dp[i][j] = dp[father[0][i]][j] + dp[i][father[1][j]] - dp[father[0][i]][father[1][j]];
    dp[i][j] += hostilities[i][j];
}

int main() {
    ll n;
    scanf("%lld", &n);
    assert(n <= 1000);
    for (ll i = 2; i <= n; i++) {
        ll x;
        scanf("%lld", &x);
        father[0][i] = x;
        sons[0][x].push_back(i);
    }
    set_pre(0);
    ll m;
    scanf("%lld", &m);
    assert(m <= 1000);
    for (ll i = 2; i <= m; i++) {
        ll x;
        scanf("%lld", &x);
        father[1][i] = x;
        sons[1][x].push_back(i);
    }
    set_pre(1);
    ll k;
    scanf("%lld", &k);
    for (ll i = 1; i <= k; i++) {
        ll a, b, c;
        scanf("%lld%lld%lld", &a, &b, &c);
        hostilities[a][b] += c;
    }
    // cerr << "setting dp\n";
    for (ll i = 1; i <= n; i++) {
        for (ll j = 1; j <= m; j++) {
            // cerr << '"' << pre[0][i] << "'" << pre[1][j];
            set_dp(pre[0][i], pre[1][j]);
        }
    }
    // cerr << "\ndone\n";
    // print_dp(n, m);
    ll q;
    scanf("%lld", &q);
    while (q--) {
        ll a, b;
        scanf("%lld%lld", &a, &b);
        printf("%lld\n", dp[a][b]);
    }
}