#include <iostream>
#define base 4000
typedef long long ll;

using namespace std;

int tab[2137][2137];
int ex[814753];

bool check(int n) {
    for (int i = 0; i < 2 * base; i++) ex[i] = false;
    for (int i = 0; i < n; i++) {
        int c = 0, r = 0;
        for (int j = 0; j < n; j++) {
            r+=tab[i][j];
            c+=tab[j][i];
        }
        if (ex[base + c] || ex[base + r] || c == r) return false;
        ex[base + c] = ex[base + r] = true;
    }
    return true;
}

void print(int n) {
    printf("TAK\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) printf("%d ", tab[i][j]);
        printf("\n");
    }
}

bool run(int n, int i, int j) {
    // cerr << "'";
    bool b;
    for (int k: {-1, 0 , 1}) {
        tab[i][j] = k;
        if (j == n - 1) {
            if (i == n - 1) {
                if (check(n)) {
                    print(n);
                    return true;
                }
            } else {
                b = run(n, i + 1, 0);
                if (b) return b;
            }
        } else {
            b = run(n, i, j + 1);
            if (b) return b;
        }
    }
    return false;
}

int main() {
    // tab[0][0] = tab[1][0] = 1;
    // tab[0][1] = 0;
    // tab[1][1] = -1;
    // if (check(2)) print(2);
    int n;
    scanf("%d", &n);
    if (n > 4) {
        printf("NIE\n");
        return 0;
    }
    // cerr << "'";
    bool b = run(n, 0, 0);
    if (!b) printf("NIE\n");
}