#include <iostream>

using namespace std;

int tab[200][200][200];
int smp[200][200][200];

int main() {
    int a, b, c;
    scanf("%d%d%d", &a, &b, &c);
    for (int i = 1; i <= b; i++) {
        for (int j = 1; j <= a; j++) {
            string s;
            cin >> s;
            for (int k = 0; k < c; k++) {
                if (s[k] == 'N') tab[i][j][k + 1] = 1;
                else tab[i][j][k + 1] = 0;
            }
        }
    }
    // for (int i = 1; i <= b; i++) {
    //     for (int j = 1; j <= a; j++) {
    //         for (int k = 1; k <= c; k++) {
    //             printf("%d", tab[i][j][k]);
    //         }
    //         printf("\n");
    //     }
    // }
    // printf("\n");
    int mx = 0;
    for (int i = 1; i <= b; i++) {
        for (int j = 1; j <= a; j++) {
            for (int k = 1; k <= c; k++) {
                // if (i == 0 && j == 0 && k == 0) smp[i][j][k] = tab[i][j][k];
                // else if (i == 0 && j == 0 && k != 0) smp[i][j][k] = smp[i][j][k - 1] + tab[i][j][k];
                // else if (i == 0 && j != 0 && k == 0) smp[i][j][k] = smp[i][j - 1][k] + tab[i][j][k];
                // else if (i != 0 && j == 0 && k == 0) smp[i][j][k] = smp[i - 1][j][k] + tab[i][j][k];
                // else if (i != 0 && j != 0 && k == 0) smp[i][j][k] = smp[i - 1][j][k] + smp[i][j - 1][k] - smp[i - 1][j - 1][k] + tab[i][j][k];
                // else if (i != 0 && j == 0 && k != 0) smp[i][j][k] = smp[i - 1][j][k] + smp[i][j][k - 1] - smp[i - 1][j][k - 1] + tab[i][j][k];
                // else if (i == 0 && j != 0 && k != 0) smp[i][j][k] = smp[i][j][k - 1] + smp[i][j - 1][k] - smp[i][j - 1][k - 1] + tab[i][j][k];
                // else if (i != 0 && j != 0 && k != 0) 
                smp[i][j][k] = smp[i - 1][j][k] + smp[i][j - 1][k] + smp[i][j][k - 1] - smp[i - 1][j][k - 1] - smp[i - 1][j - 1][k] - smp[i][j - 1][k - 1] + smp[i - 1][j - 1][k - 1] + tab[i][j][k];
            }
        }
    }
    for (int i = 1; i <= b; i++) {
        for (int j = 1; j <= a; j++) {
            for (int k = 1; k <= c; k++) {
                for (int x = 0; x <= min(b - i, a - j); x++) {
                    for (int y = 0; y <= c - k; y++) {
                        if (smp[i + x][j + x][k + y] - smp[i + x][j + x][k - 1] - smp[i + x][j - 1][k + y] - smp[i - 1][j + x][k + y] + smp[i - 1][j - 1][k + y] + smp[i + x][j - 1][k - 1] + smp[i - 1][j + x][k - 1] - smp[i - 1][j - 1][k - 1] == (x + 1) * (x + 1) * (y + 1)) mx = max(mx, (x + 1) * (y + 1));
                    }
                }
                for (int x = 0; x <= min(b - i, c - k); x++) {
                    for (int y = 0; y <= a - j; y++) {
                        if (smp[i + x][j + y][k + x] - smp[i + x][j + y][k - 1] - smp[i + x][j - 1][k + x] - smp[i - 1][j + y][k + x] + smp[i - 1][j - 1][k + x] + smp[i + x][j - 1][k - 1] + smp[i - 1][j + y][k - 1] - smp[i - 1][j - 1][k - 1] == (x + 1) * (x + 1) * (y + 1)) mx = max(mx, (x + 1) * (y + 1));
                    }
                }
                for (int x = 0; x <= min(c - k, a - j); x++) {
                    for (int y = 0; y <= b - i; y++) {
                        if (smp[i + y][j + x][k + x] - smp[i + y][j + x][k - 1] - smp[i + y][j - 1][k + x] - smp[i - 1][j + x][k + x] + smp[i - 1][j - 1][k + x] + smp[i + y][j - 1][k - 1] + smp[i - 1][j + x][k - 1] - smp[i - 1][j - 1][k - 1] == (x + 1) * (x + 1) * (y + 1)) mx = max(mx, (x + 1) * (y + 1));
                    }
                }
            }
        }
    }   
    printf("%d\n", mx * 4);
}