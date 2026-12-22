#include <iostream>

using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    n %= 100;
    if (n == 1) printf("cukierek\n");
    else if (n >= 11 && n <= 19) printf("cukierkow\n");
    else {
        switch (n % 10) {
            case 2:
            case 3:
            case 4:
                printf("cukierki\n");
                break;
            default:
                printf("cukierkow\n");
        }
    }
}