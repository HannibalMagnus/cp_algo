#include <iostream>
typedef long long ll;

using namespace std;

int tab[2137][2137];

void print(int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) printf("%d ", tab[i][j]);
        printf("\n");
    }
}

void fill(int n, int element) {
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) tab[i][j] = element;
}

int main() {
    int n;
    scanf("%d", &n);
    if (n % 2 == 1) {
        printf("NIE\n");
        return 0;
    }
    printf("TAK\n");
    fill(n, -1);
    for (int i = 0; i < n; i++) tab[i][0] = 1;
    for (int j = 1; j < n; j += 2) {
        for (int i = 1; i < n - j; i++) tab[n - i][j] = tab[n - i][j + 1] = 1;
        tab[j][j] = -1;
        tab[j - 1][j] = 0;
    }
    print(n); 
}  