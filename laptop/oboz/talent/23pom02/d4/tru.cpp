#include <iostream>
#include <vector>
#include <unordered_map>
#define mod 998244353
typedef long long ll;

using namespace std;

ll n_k[905][505];

void set_n_k(ll n, ll k) {
    // ll scr = 1;
    // for (int i = k + 1; i <= n; i++) {
    //     scr *= i;
    //     scr %= mod;
    // }
    // for (int i = 1; i <= k; i++) {
    //     scr = mod_div(scr, i);
    // }
    // return scr;
    if (n == k || k == 0) n_k[n][k] = 1;
    else n_k[n][k] = n_k[n - 1][k] + n_k[n - 1][k - 1];
    n_k[n][k] %= mod;
}

ll n_e(pair <int, int> x, pair <int, int> y) {
    int dist_x = abs(x.first - y.first);
    int dist_y = abs(x.second - y.second);
    return n_k[dist_x + dist_y][dist_x];
}

vector <pair <int, int> > strawberries[213700];

ll few_berries(vector <pair <int, int> > &berries) {
    ll scr = 0;
    for (int i = 0; i < (int)berries.size(); i++)
     for (int j = i; j < (int)berries.size(); j++)
     if (berries[i].first <= berries[j].first && berries[i].second <= berries[j].second) {
        scr += n_e(berries[i], berries[j]);
        scr %= mod;
    }
    return scr;
}

int dp[814][814];
ll many_berries(vector <pair <int, int> > &berries, int n) {
    int berry_index = 0;
    ll scr = 0;
    for (int i = 1; i <= n; i++)
     for (int j = 1; j <= n; j++) {
        dp[i][j] = dp[i - 1][j] + dp[i][j - 1];
        if (berries[berry_index] == make_pair(i, j)) {
            dp[i][j]++;
            scr += dp[i][j];
            if (++berry_index >= n) break;
        }
    }
    return scr;
}

int main() {
    ll scr = 0;
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++)
     for (int j = 1; j <= n; j++) {
        int type;
        scanf("%d", &type);
        strawberries[type].push_back({i, j});
    }
    n_k[0][0] = 1;
    for (int i = 1; i <= n + 50; i++)
     for (int k = 0; k <= n + 50; k++)
     set_n_k(i, k);
    for (auto berries: strawberries)
     if ((int)berries.size() >= n) scr += many_berries(berries, n);
     else scr += few_berries(berries);
    printf("%lld\n", scr);
}