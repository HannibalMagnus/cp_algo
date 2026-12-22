#include <iostream>

using namespace std;

int t[12345];

int pop_count(int bit_mask) {
    int cnt = 0;
    for (int i = 0; i < 25; i++) {
        if ((1 << i) & bit_mask) cnt++;
    }
    return cnt;
}

bool check(int bitmask, int n) {
    for (int i = 1; i < n; i++) {
        if ((1 << i) & bitmask) if(!((1 << ((i - 1) / 2)) & bitmask)) return false;
    }
    return true;
}

int value(int bitmask) {
    int val = 0;
    for (int i = 0; i < 20; i++) {
        if ((1 << i) & bitmask) val += t[i];
    }
    return val;
}

int main() {
    int n, k;
    scanf("%d%d", &n, &k);
    k >>= 1;
    for (int i = 0; i < (1 << n) - 1; i++) {
        int a, b;
        scanf("%d%d", &a, &b);
        t[i] = a + b;
    }
    int mx = 0;
    for (int i = 0; i < 1 << ((1 << n) - 1); i++) {
        // cerr << check(i, n);
        if (check(i, (1 << n) - 1) && pop_count(i) <= k) {
            mx = max(mx, value(i));
        }
    }
    printf("%d\n", mx);
}