#include <iostream>
typedef long long ll;

using namespace std;

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        ll n, k;
        scanf("%lld %lld", &n, &k);
        if (n % 2 == 0 || (k % 2 == 1 && n >= k)) printf("YES\n");
        else printf("NO\n");
    }
}