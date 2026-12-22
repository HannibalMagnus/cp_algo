#include <iostream>

using namespace std;

int main() {
    int n, m, k;
    cin >> n >> m >> k;
    cout << n << ";" << m << ";" << k << "|";
    while (m--) {
        int a, b, c;
        cin >> a >> b >> c;
        cout << a << ";" << b << ";" << c << "|";
    }
    int g;
    cin >> g;
    cout << g << "|";
    while (g--) {
        int a, b;
        cin >> a >> b;
        cout << a << ";" << b << "|";
    }
    cout << "\n";
}