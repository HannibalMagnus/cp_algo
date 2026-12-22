#include <iostream>
#define mod 998244353
typedef long long ll;

using namespace std;

ll go(int n, int a, int b, int c, int x = 0, int y = 0, int z = 0) {
    if (a == x && b == y && c == z && n == 0) return 1;
    if (n == 0) return 0;
    return (
    go(n - 1, a, b, c, x + 1, y, z) + 
    go(n - 1, a, b, c, x, y + 1, z) + 
    go(n - 1, a, b, c, x, y, z + 1) +
    go(n - 1, a, b, c, x - 1, y, z) +
    go(n - 1, a, b, c, x, y - 1, z) +
    go(n - 1, a, b, c, x, y, z - 1)
    ) % mod;
}

int main() {
    int n, a, b, c;
    scanf("%d%d%d%d", &n, &a, &b, &c);
    printf("%lld\n", go(n, a, b, c));
}