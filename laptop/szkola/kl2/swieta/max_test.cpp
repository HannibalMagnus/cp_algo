#include <iostream>

using namespace std;

int main() {
    int n = 300'000, k = 3, q = 300'000;
    printf("%d %d %d\n", n, k, q);
    for (int i = 0; i < n; i++) printf("%d ", i);
    printf("\n");
    for (int i = 0; i < q / 2; i++) printf("0 0 %d\n1 0 %d 0 %d\n", n - 1, n - 1, n - 1);
}