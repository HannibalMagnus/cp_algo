#include <iostream>
#include <cmath>
typedef long long ll;

using namespace std;

// ll pow(ll a, ll b) {
//     if (b == 0) return 1;
//     ll c = pow(a, b / 2);
//     c *= c;
//     c %= 998'244'353;
//     return (b % 2 == 0) ? c : (c * a) % 998'244'353;
// }

// ll mod_div(ll a, ll b) {
//     return ((a * pow(b, 998'244'353 - 2)) % 998'244'353);
// }

// ll n_k(ll n, ll k) {
//     ll scr = 1;
//     for (int i = k + 1; i <= n; i++) {
//         scr *= i;
//         scr %= 998'244'353;
//     }
//     for (int i = 1; i <= k; i++) {
//         scr = 998'244'353_div(scr, i);
//     }
//     return scr;
// }

int n_k[10005][10005];

void set_n_k(ll n, ll k) {
    if (n == k || k == 0) n_k[n][k] = 1;
    else n_k[n][k] = n_k[n - 1][k] + n_k[n - 1][k - 1];
    n_k[n][k] %= 998'244'353;
}

int main() {
    cerr << sizeof(n_k) / (1 << 20);
    ll n, a, b, c;
    scanf("%lld%lld%lld%lld", &n, &a, &b, &c);
    if (n - a - b - c < 0 || (n - a - b - c) % 2 == 1) {
        printf("0\n");
        return 0;
    }
    n_k[0][0] = 1;
    for (int i = 1; i <= n + 5; i++)
     for (int k = 0; k <= i; k++)
     set_n_k(i, k);
    ll scr = 0;
    for (int i = a; i <= n - b - c; i++)
     for (int j = b; j <= n - i - c; j++) {
        scr += (ll)n_k[n][i] * n_k[n - i][j];
        scr %= (ll)998'244'353;
    }
    printf("%lld\n", (scr % 998'244'353));
    // int spare = n - (a + b + c);
    // if (spare % 2 == 1) {
    //     printf("0\n");
    //     return 0;
    // }
    // ll shortest_combinations = (n_k(a + b + c, a) * n_k(b + c, b)) % 998'244'353;
    // ll random_arrows_combinations = pow(6, spare / 2);
    // ll add_combinaitons = (n_k(n, spare) * random_arrows_combinations) % 998'244'353;

}