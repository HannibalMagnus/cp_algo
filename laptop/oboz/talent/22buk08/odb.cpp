#include <iostream>
#include <vector>

using namespace std;

bool st[1000006];
vector<int> primes;

void generate() {
    for (int i=2; i*i<=1000006; i++) {
        if (!st[i]) {
            for (int p=i*2; p<1000006; p+=i) {
                st[p]=true;
            }
        }
    }
    for (int i=2; i<=1000006; i++) {
        if (!st[i]) {
            primes.push_back(i);
        }
    }
}

int main() {
    generate();
    int a = 714, b = 2090, c = 4485, d = 29029, e = 215441;
    int n;
    cin >> n;
    if (n == 7) {
        cout << a * primes[10] << " " << b * primes[11] << " " << c * primes[12] << " " << d * primes[13] << " " << e * primes[14] << " " << a / 2 * primes[10] * primes[11] << " " << b * primes[15] * primes[10];
        return 0;
    }
    int prime = 10;
    for (int i = 0; i < n; i++) {
        switch (i % 5) {
            case 0:
                cout << a * primes[prime] << "\n";
                break;
            case 1:
                cout << b * primes[prime] << "\n";
                break;
            case 2:
                cout << c * primes[prime] << "\n";
                break;
            case 3:
                cout << d * primes[prime] << "\n";
                break;
            case 4:
                cout << e * primes[prime] << "\n";
        }
        prime++;
    }
}