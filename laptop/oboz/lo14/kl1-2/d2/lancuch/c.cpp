#include <iostream>
#include <chrono>

using namespace std;

int main() {
    srand(chrono::high_resolution_clock::now().time_since_epoch().count());
    int n, m;
    scanf("%d%d", &n, &m);
    m++;
    while (m--) {
        printf("%d\n", rand() % (n / 2) + 1);
    }
}