#include <iostream>
#define mod 1000000007
typedef long long ll;

using namespace std;

bool mine[1000006];
ll dp1[1000006], dp2[1000006];
int dp_1(int x) {return (x < 0) ? 0 : (mine[x]) ? 0 : dp1[x];}
int dp_2(int x) {return (x < 0) ? 0 : (mine[x]) ? 0 : dp2[x];}

int main() {
    int n, a, b, c;
    scanf("%d%d%d%d", &n, &a, &b, &c);
    for (int i = 0; i < n; i++) scanf("%d", &mine[i]);
    dp1[0] = 1;
    for (int i = 1; i <= n; i++) {
        dp1[i] = dp_1(i - a) + dp_1(i - b);
        if (dp1[i] > mod) dp1[i] %= mod;
        dp2[i] = dp_2(i - a) + dp_2(i - b) + dp_1(i - c);
        if (dp2[i] > mod) dp2[i] %= mod;
    }
    while (n--) {
        int x = dp_1(n) + dp_2(n);
        if (x > 0) {
            printf("%d %d\n", n + 1, x % mod);
            break;
        }
    }
}