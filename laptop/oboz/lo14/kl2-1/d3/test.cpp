#include <iostream>

using namespace std;


int main() {
    int x;
    scanf("%d", &x);
    printf("%d\n", __builtin_clz(x));
}