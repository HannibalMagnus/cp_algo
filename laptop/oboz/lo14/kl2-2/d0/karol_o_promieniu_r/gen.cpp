#include <iostream>
#include <random>

using namespace std;

int random(int a, int b) {
    return rand() % (b - a + 1) + a;
}

void print() {
    cout << random(-5, 5) << " " << random(-5, 5) << " " << random(-5, 5) << " " << random(-5, 5) << "\n";
}

int main(int argc, char **argv) {
    if (argc > 1) srand(atoi(argv[1]));
    int n = random(1, 10), r = random(1, 10);
    cout << n << " " << r << "\n";
    print();
    for (int i = 1; i <= n; i++) print();
}