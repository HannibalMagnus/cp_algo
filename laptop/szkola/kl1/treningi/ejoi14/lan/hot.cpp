#include <iostream>

using namespace std;

int main() {
    int n, zero_cnt = 0, one_cnt = 0;
    string s;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        int x;
        scanf("%d", &x);
        if (x % 3 == 0) {
            zero_cnt++;
            s += '0';
        } else {
            one_cnt++;
            s += '1';
        }
    }
    if (one_cnt == zero_cnt) cout << 0 << "\n" << s;
    else if (one_cnt > zero_cnt) {
        int index = 0;
        while (one_cnt > zero_cnt) {
            if (s[index] == '1') {
                s[index] = '0';
                one_cnt--;
                zero_cnt++;
            }
            index++;
        }
        cout << 0 << "\n" << s;
    } else {
        int index = 0;
        while (one_cnt < zero_cnt) {
            if (s[index] == '0') {
                s[index] = '1';
                one_cnt++;
                zero_cnt--;
            }
            index++;
        }
        cout << 2 << "\n" << s;
    }
}