#include <iostream>

using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    for (int i = 1; i < n; i++) printf("9");
    printf("8");
    for (int i = 1; i < n; i++) printf("0");
    printf("1\n");
}