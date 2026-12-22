#include <iostream>

using namespace std;

int random(int a, int b) {
    return rand() % (b - a + 1) + a;
}

int maxn = 10, maxl = 10, maxm = 10;

int main(int argc, char **argv) {
    srand(atoi(argv[1]));
    int n = random(2, maxn);
    int l = random(1, maxl);
    int m = random(2, maxm);
    // int n = 100, l = 10, m = 100;
    cout << n << " " << l << " " << m << "\n";
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= l; j++) cout << (char)random('a', 'e');
        cout << "\n";
    }
    for (int i = 1; i <= m; i++) {
        int p1 = 0, w1 = 0, p2 = 0, w2 = 0;
        while (p1 == p2 && w1 == w2) {
            p1 = random(1, n);
            p2 = random(1, n);
            w1 = random(1, l);
            w2 = random(1, l);
        }
        cout << p1 << " " << w1 << " " << p2 << " " << w2 << "\n";
    }
}