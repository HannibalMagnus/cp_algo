#include <iostream>

using namespace std;

int main(int argc, char **argv) {
    int n = atoi(argv[1]);
    printf("%d\n", 2 * n);
    for (int i = 1; i <= 2 * n; i++) printf("%d %d\n", n, i);
}