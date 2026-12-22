#include <iostream>
typedef long long ll;
const long long mod = 1000000007;

using namespace std;

int mult(int a, int b) {
    ll x = a, y = b;
    int z = (x * y) % mod;
    return z;
}

int expm(int a, int b) {
    if (b == 0) return 1;
    int c = expm(a, b/2);
    if (b % 2 == 0) return mult(c, c);
    return mult(mult(c, c), a);
}

int divm(int a, int b) {
    return mult(a, expm(b, mod - 2));
}

int main() {
    ios_base::sync_with_stdio(0);
    int n, k;
    scanf("%d%d", &n, &k);
    int scr = 1;
    if (n - k > k) {
        for (int i = n - k + 1; i <= n; i++) scr = mult(scr, i);
        for (int i = 2; i <= k; i++) scr = divm(scr, i);
    } else {
        for (int i = k + 1; i <= n; i++) scr = mult(scr, i);
        for (int i = 2; i <= n - k; i++) scr = divm(scr, i);
    }
    printf("%d\n", scr);
    return 0;
}
