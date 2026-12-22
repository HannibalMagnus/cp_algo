#include <iostream>

using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        string s;
        cin >> s;
        bool b = true;
        for (int i = n - 1; i >= 0; i--) {
            if (i == 0) {
                if (!b) {
                    cout << "NIE\n";
                } else {
                    cout << "TAK\n";
                }
                i = -1;
            } else if (s[i] == 'b' && s[i - 1] == 'a') {
                if (!b) {
                    cout << "NIE\n";
                } else {
                    cout << "TAK\n";
                }
                i = -1;
            } else {
                b ^= 1;
            }
        }
    }
}