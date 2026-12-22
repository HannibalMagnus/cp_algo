#include <iostream>
#include <vector>

using namespace std;

int n;
vector <int> podz;

void podZb(int mn) {
    for (int i = mn; i <= n; i++) {
        if (i == n) {
            for (int j: podz) {
                printf("%d ", j);
            }
            printf("%d\n", i);
        } else {
            for (int j: podz) {
                printf("%d ", j);
            }
            printf("%d\n", i);
            podz.push_back(i);
            podZb(i + 1);
            podz.pop_back();
        }
    }
}

int main() {
    scanf("%d", &n);
    podZb(1);
}