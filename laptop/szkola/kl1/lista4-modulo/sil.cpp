#include <iostream>
#include <cmath>
typedef long long ll;

using namespace std;

int pow2[30];
bool st[10000007];

void generate(int n) {
    st[0] = st[1] = true;
    for (int i = 2; i < n; i++) {
        if (!st[i]) {
            for (int p = i * 2; p < n; p += i) {
                st[p] = true;
            }
        }
    }
}

int main() {
    int n;
    scanf("%d", &n);
    generate(n);
    double scr = 0;
    for (int i = 0; i <= n; i++) if(!st[i]) {
        ll pw = i, i2 = 1;
        while (pw <= n) {
            pow2[i2] = n / pw;
            pw *= i;
            i2++;
        }
        int pows = 0;
        for (int j = 28; j >= 0; j--) {
            pows += (pow2[j] - pow2[j + 1]) * j;
            pow2[j + 1] = 0;
        }
        scr += log10(pows + 1);
    } 
    int x = scr + 0.999999;
    printf("%d\n", x);
}