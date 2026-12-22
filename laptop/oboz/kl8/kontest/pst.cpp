#include <iostream>

using namespace std;

string bits[200];
int nums[200];

int main() {
    int n, k;
    cin >> n >> k;
    for (int i = 0; i < n; i++) {
        cin >> bits[i];
    }
    int c = 0, mn = k, mnc = 0;
    while (c < (1 << k)) {
        int mx = 0;
        for (int i = 0; i < n; i++) {
            int x = 0;
            for (int j = 0; j < k; j++) {
                if ((c & (1 << (k - j - 1))) > 0)
                    if (bits[i][j] == '1') x++;
                else {
                    if (bits[i][j] == '0') x++;
                }
            }
            mx = max(mx, x);
        }
        if (mx < mn) {
            mn = mx;
            mnc = c;
        }
    }
    cout << c;
}