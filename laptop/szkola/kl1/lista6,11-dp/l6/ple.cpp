#include <iostream>
#define min_inf -1000000009
typedef long long ll;

using namespace std;

ll dp[1003];

ll get_dp(int x) {return (x < 0) ? min_inf : dp[x];}

int main() {
    for (int i = 1; i < 1003; i++) dp[i] = min_inf;
    int n;
    scanf("%d", &n);
    while (n--) {
        int v, w;
        scanf("%d%d", &w, &v);
        for (int i = 1000; i > 0; i--) {
            dp[i] = max(dp[i], get_dp(i - w) + v);
        }
    }
    int w;
    scanf("%d", &w);
    ll mx = min_inf;
    for (int i = 0; i <= w; i++) mx = max(mx, dp[i]);
    printf("%lld\n", mx);
    return 0;
}