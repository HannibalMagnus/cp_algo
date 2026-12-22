#include <iostream>

using namespace std;

int main() {
    printf("1\n");
    int n = 100'000, c = 100;
    printf("%d %d\n", n, c);
    for (int i = 1; i < n; i++) {
        printf("%d %d\n", i, i + 1);
    }
    printf("0\n");
}