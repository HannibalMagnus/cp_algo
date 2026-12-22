#include <iostream>

using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    if (n <= 4) {
        switch (n) {
            case 1: printf("%d", 3); break;
            case 2: printf("%d", 5); break;
            case 3: printf("%d", 7); break;
            case 4: printf("%d", 8);
        }
    } else {
        n -= 4;
        int x = (n - 1) % 3 + 1;
        n = ((n - 1) / 3) * 4;
        switch (x) {
            case 1: printf("%d", n + 9); break;
            case 2: printf("%d", n + 11); break;
            case 3: printf("%d", n + 12); break;
        }
    }
}