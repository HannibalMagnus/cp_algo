#include <iostream>

using namespace std;

int main() {
    long long a, b, c;
    cin >> a >> b >> c;
    int d = a^b, e = a^c, f = b^c, g = a^b^c;
    if ((a^b^c)==0) {
        cout << "Basia"/* << " " << d << " " << e << " " << f << " " << g*/;
    } else {
        cout << "Ania"/* << " " << d << " " << e << " " << f << " " << g*/;
    }
}