#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int t[814];

int mx = 0;
void backtrack(int n, int k) {
    if (k == 0) {
        for (int i = 1; i <= n; i++) mx = max(mx, t[i]);
        return;
    }
    if (t[1] >= t[0]) {
        t[0]++;
        backtrack(n, k - 1);
        t[0]--;
    }
    for (int i = 2; i < n; i++) {
        if (t[i - 1] >= t[i] && t[i - 1] >= t[i]) {
            t[i]++;
            backtrack(n, k - 1);
            t[i]--;
        }
    }
    if (t[n] >= t[n - 1]) {
        t[n]++;
        backtrack(n, k - 1);
        t[n]--;
    }
}

int main() {
    int n, k;
    scanf("%d%d", &n, &k);
    for (int i = 1; i <= n; i++) {
        scanf("%d", &t[i]);
    }
    printf
}