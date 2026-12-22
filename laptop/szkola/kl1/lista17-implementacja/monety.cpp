#include <iostream>
#include <algorithm>
#define max_amount 10'000

using namespace std;

int dp[max_amount + 3];
int path[max_amount + 3];
bool get_dp(int x) {return (x < 0) ? false : dp[x];}

int coins[2'000];

int main() {
    dp[0] = 1;
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) scanf("%d", &coins[i]);
    sort(coins, coins + n);
    while (n--) {
        int x = coins[n];
        for (int j = 1; j <= max_amount; j++)
         if (get_dp(j - x)) {
            path[j] = j - x;
            dp[j] =  dp[j - x] + 1;
        }
    }
    int k;
    scanf("%d", &k);
    if (!dp[k]) {
        printf("NIE\n");
        return 0;
    }
    printf("%d\n", dp[k] - 1);
    while (path[k] != k) {
        printf("%d ", k - path[k]);
        k = path[k];
    }
    printf("\n");
}