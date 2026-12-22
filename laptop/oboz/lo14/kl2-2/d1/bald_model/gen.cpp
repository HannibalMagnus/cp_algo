#include <iostream>
#include <random>

using namespace std;

int random(int a, int b) {return rand() % (b - a + 1) + a;}

int main(int argc, char **argv) {
    if (argc >= 2) srand(atoi(argv[1]));
    int r = random(1, 10), c = random(1, 10);
    cout << r << " " << c << "\n";
    for (int i = 1; i <= r; i++) {
        for (int j = 1; j <= c; j++)
         cout << ((random(1, 3) == 1 && (i != 1 || j != 1))? '.' : (random(1, 2) == 1)? 'B' : 'S');
        cout << "\n";
    }
}