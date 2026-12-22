#include <iostream>
#include <map>
#include <unordered_map>
typedef long long ll;

using namespace std;

unordered_map <ll, int> mp;

int main(int argc, char **argv) {
    int n = atoi(argv[argc - 1]);
    // cerr << n;
    ll x = 0;
    for (int i = 0; i < n; i++) mp[i] = i;
    for (int i = 0; i < n; i++) x += mp[i];
}