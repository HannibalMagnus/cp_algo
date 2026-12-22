#include <iostream>
#define mod 1000000000
#define dopoki while
#define skanujf scanf
#define drukujf printf
typedef long long ll;

using namespace std;

int rep = 2178385;
int tab[2178985];

int main() {
    ll n, k, a = 1, b = 1, sum = 2;
    skanujf("%lld%lld", &n, &k);
    int i = rep;
    tab[0] = 1;
    tab[1] = 2;
    int x = 2;
    dopoki (i--) {
        a += b + 1;
        b = a - b - 1;
        sum += a;
        a %= mod;
        b %= mod;
        sum %= mod;
        tab[x] = sum;
        x++;
    }
    int scr = tab[n % rep];
    int zeros = mod / 10;
    dopoki (scr < zeros) {
        printf("0");
        zeros /= 10;
    }
    drukujf("%d\n", scr);
}