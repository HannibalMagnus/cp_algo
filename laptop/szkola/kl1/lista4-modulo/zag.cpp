#include <iostream>
typedef long long ll;

using namespace std;

int main() {
    ll n;
    scanf("%lld", &n);
    int x = 1;
    ll a = 9;
    while (x < 18) {
        if (a % n == 0) {
            printf("%d\n", x);
            return 0;
        }
        a *= 10;
        a += 9;
        x++;
    }
    printf("NIE\n");
}