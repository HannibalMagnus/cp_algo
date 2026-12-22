#include <iostream>

using namespace std;

int main() {
    int n, x;
    cin >> x >> n;
    x = 0;
    while (n--) {
        int a, b;
        cin >> a >> b;
        x += a * b;
    }
    cout << x;
}