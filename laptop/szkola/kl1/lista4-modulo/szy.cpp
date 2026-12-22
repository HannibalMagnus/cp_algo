#include <iostream>
typedef long long ll;

using namespace std;

int mod;

int mult(int a, int b) {
    ll x = a, y = b;
    int z = (x * y) % mod;
    return z;
}

int main() {
    ios_base::sync_with_stdio(0);
    int a, b, x = 1;
    scanf("%d%d%d", &a, &b, &mod);
    a %= mod;
    for (int i = 0; i <= mod; i++) {
        if (x == b) {
            printf("%d\n", i);
            return 0;
        }
        x = mult(x, a);
    }
    printf("NIE\n");
}