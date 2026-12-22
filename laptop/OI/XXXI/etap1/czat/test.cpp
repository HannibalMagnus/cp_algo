#include <iostream>
typedef long long ll;

using namespace std;

int main() {
    int n = 1'000'000;
    int k = n - 1;
    ll a = 1'000'000'000'000'000'000 - 1'000'000;
    ll b = 1'000'000'000'000'000'000 - 1;
    printf("%d %d %lld %lld\n", n, k, a, b);
    for (int i = 0; i < n; i++) printf("a");
    printf("\n");
}