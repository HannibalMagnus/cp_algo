#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll rand(ll a, ll b) {
	return a + rand() % (b - a + 1);
}

int main(int argc, char* argv[]) {
	srand(chrono::high_resolution_clock::now().time_since_epoch().count());
    // int n = rand(1, 5000);
    // cout << n << " " << rand(1, 1000000000000000000) << "\n";
    int n = 50;
    cout << n << " " << 272973 << "\n";
    for (int i = 0; i < n; i++) cout << rand(1, 1000000000000) << " ";
    // cout << n << " " << rand(1, 10000) << "\n";
    // for (int i = 0; i < n; i++) cout << rand(1, 100) << " ";
}