#include <iostream>
#include <ctime>
#include <chrono>
typedef long long ll;

using namespace std;

ll rand(ll a, ll b) {
	return a + rand() % (b - a + 1);
}

ll tab[1000006];
int check(ll a, ll b, ll n) {
    ll scr = 0, delta = (tab[b] - tab[a]) / (b - a);
    for (int i = 0; i < n; i++) {
        ll x = tab[a] + delta * (i - a);
        if (tab[i] != x) scr++;
        if (x < 0 || x > 1000000000000000000) return n + 20;
    }
    return (int)scr;
}

int main() {
    srand(chrono::high_resolution_clock::now().time_since_epoch().count());
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) scanf("%lld", &tab[i]);
    if (n == 1) {
        printf("0\n");
        return 0;
    }
    int mn = n;
    for (int i = 0; i < 30; i++) {
        int a = rand(0, n - 2);
        int b = rand(a + 1, n - 1);
        mn = min(mn, check(a, b, n));
    }
    if (mn > n / 2) {
        printf("NIE\n");
    } else {
        printf("%d\n", mn); 
    }
}