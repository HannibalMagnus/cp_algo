#include <iostream>
#include <unordered_map>
#include <queue>
typedef long long ll;

using namespace std;

unordered_map <ll, int> dp;

int main() {
    ll n, k;
    scanf("%lld%lld", &n, &k);
    dp[0] = 0;
    while (n--) {
        // printf(":::::::");
        ll item;
        scanf("%lld", &item);
        queue <pair <ll, int>> toAdd;
        // printf(".%lld\n", item);
        // int x = 100;
        for (auto i: dp) {
            toAdd.push({i.first + item, i.second});
            // printf("/%lld %d\n", i.first + item, i.second);
            // x--;
            // if (x == 0) break;
        }
        // printf("\"%lu\n", toAdd.size());
        while (!toAdd.empty()) {
            ll a = toAdd.front().first;
            int b = toAdd.front().second;
            if (dp[a]) dp[a] = min(dp[a], b + 1);
            else dp[a] = b + 1;
            toAdd.pop();
            // printf("-%lld %d\n", a, dp[a]);
        }
        // printf("'\n");
    }
    for (auto i: dp) {
        if (i.first == k) {
            printf("%d\n", i.second);
            return 0;
        }
        // printf("%lld %d\n", i.first, i.second);
    }
    printf("NIE\n");
}