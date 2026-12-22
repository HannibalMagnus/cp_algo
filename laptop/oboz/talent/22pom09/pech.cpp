#include <iostream>

using namespace std;

double s, w, k;

double d(double x) {
    if (x == 0) return 0;
    else return (d(x - 1) + k) / 3;
}

int main() {    
    cin >> s >> w >> k;
    cout << k + d(w / k - 1) - s << "\n";
}