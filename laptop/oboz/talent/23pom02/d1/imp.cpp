#include <iostream>
#define mod 998244353
#define maxn 1000006
#define maxb 17
typedef long long ll;
 
using namespace std;
 
ll pow(int a, int b) {
    if (b == 0) return 1;
    ll c = pow(a, b / 2);
    return (b % 2 == 0) ?
      (c * c) % mod:
      (((c * c) % mod) * a) % mod;
}
 
ll nk[maxn];
 
void generate_nk(int n, int k) {
    nk[k] = nk[k - 1];
    nk[k] *= n - (k - 1); nk[k] %= mod;
    nk[k] *= pow(k, mod - 2); nk[k] %= mod;
}
 
int scr[1 << maxb];
 
int main() {
    ios_base::sync_with_stdio(false);
    cout.tie(0);
    int b, n;
    scanf("%d%d", &b, &n);
    nk[0] = 1;
    for (int k = 1; k <= n; k++) generate_nk(n, k);
    for (int i = 0; i <= n; i++) {
        scr[i & ((1 << b) - 1)] += nk[i];
        scr[i & ((1 << b) - 1)] %= mod;
    }
    for (int i = 0; i < (1 << b); i++)
     //printf("%d ", scr[i]);
     cout << scr[i] << " ";
    printf("\n");
}