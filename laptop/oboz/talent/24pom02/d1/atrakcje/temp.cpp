#include <iostream>

using namespace std;

int main() {
    int n = 20'000, m = 19'999, k = 20;
    printf("%d %d %d\n", n, m, k);
    for (int i = 1; i < n; i++) printf("%d %d 1\n", i, i + 1);
    printf("0\n");
}