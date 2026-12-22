#include <iostream>
#include <unordered_map>
#include <iomanip>
typedef long long ll;

using namespace std;

unordered_map <int, ll> fib2_mem;

ll fib2(int x) {
    if (x <= 3) return 1;
    if (fib2_mem[x]) return fib2_mem[x];
    return fib2_mem[x] = fib2(x - 1) + fib2(x - 4);
}

int main(int argc, char **argv) {
    cout << fixed << setprecision(30);
    int n = atoi(argv[1]);
    printf("%d\n", n);
    for (int i = 1; i <= n; i++) 
     cout << (long double)fib2(i) / fib2(i - 1) << "\n";
}