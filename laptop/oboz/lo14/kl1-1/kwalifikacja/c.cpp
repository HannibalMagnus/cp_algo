#include <iostream>
typedef long long ll;

using namespace std;

bool win[4000];
// bool pow(int n) {
//     if (n == 1) return true;
//     else if (n % 2 == 0) return pow(n / 2);
//     return false;
// }

int main() {
    ll n;
    scanf("%lld", &n);
    // win[1] = true;
    // for (int i = 2; i <= n; i++) {
    //     for (int j = 1; j <= i / 2; j++) {
    //         if (!win[i - j]) {
    //             win[i] = true;
    //             break;
    //         }
    //     }
    // }
    // int l = 0;
    // for (int i = 1; i <= n; i++) if (!win[i]) {
    //     printf("%d ", i - l);
    //     l = i;
    // }
    // printf("\n");
    // if (n == 0) {
    //     printf("NIE\n");
    //     return 0;
    // }
    // ll x = 0, m = 1;
    // while (x + m <= n) {
    //     x++;
    //     m *= 2;
    //     // cerr << x + m - 1 << " ";
    //     if (x + m - 1 == n) {
    //         printf("NIE\n");
    //         return 0;
    //     }
    // }
    // printf("TAK\n");
    if (n == 0) {
        printf("NIE\n");
        return 0;
    } else  if (n == 1) {
        printf("TAK\n");
        return 0;
    }
    ll dist = 3, x = 2;
    while (x <= n) {
        if (x == n) {
            printf("NIE\n");
            return 0;
        }
        x += dist;
        dist *= 2;
    }
    printf("TAK\n");
    return 0;
}