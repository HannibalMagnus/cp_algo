#include <iostream>
typedef long long ll;

using namespace std;

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        int n;
        scanf("%d", &n);
        ll scr = 1;
        for (int i = 0; i < n; i++) {
            ll temp;
            scanf("%lld", &temp);
            scr *= temp;
        }
        printf("%lld\n", (scr + n - 1) * 2022);
    }
}