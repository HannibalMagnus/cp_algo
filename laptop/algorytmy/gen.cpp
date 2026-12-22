#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll rand(ll a, ll b) {
	return a + rand() % (b - a + 1);
}

int main(int argc, char* argv[]) {
	srand(chrono::high_resolution_clock::now().time_since_epoch().count());
}