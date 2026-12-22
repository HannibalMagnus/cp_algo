#include <iostream>
#include <vector>

using namespace std;

int n;
vector <int> podz;

void podZb(int mn, int cnt) {
    for (int i = mn; i <= n - cnt + 1; i++) {
        if (cnt == 1) {
            for (int j: podz) {
                printf("%d ", j);
            }
            printf("%d\n", i);
        } else {
            podz.push_back(i);
            podZb(i + 1, cnt - 1);
            podz.pop_back();
        }
    }
}

int main() {
    int k;
    scanf("%d%d", &n, &k);
    podZb(1, k);
}