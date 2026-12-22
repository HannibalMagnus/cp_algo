#include <iostream>

using namespace std;

int main() {
    int n;
    cin >> n;
    if (n == 1) {
	cout << "0\n";
	exit(0);
    }
    for (int i = 2; i * i <= n; i++)
     if (n % i == 0) {
	cout << "0\n";
	exit(0);
    }
    cout << "1\n";
    exit(0);
}

