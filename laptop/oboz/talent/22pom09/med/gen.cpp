#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll rand(ll a, ll b) {
	return a + rand() % (b - a + 1);
}

int main(int argc, char* argv[]) {
	srand(chrono::high_resolution_clock::now().time_since_epoch().count());
    std::random_device rd;
    std::mt19937 g(rd());
    int n = rand(1, 25) * 2 + 1;
    printf("%d 20000\n", n);
    for (int i = 0; i < n; i++) printf("%d ", rand(1, 100));
    printf("\n");
    for (int i = 0; i < n; i++) printf("%d ", rand(1, 100));
    printf("\n");
}