#include <iostream>
#include <unordered_map>
#include <vector>
typedef long long ll;

using namespace std;

unordered_map <int, bool> mp;
int tab[200005];

int main() {
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        int x;
        scanf("%d", &x);
        mp[x] = true;
        tab[i] = x;
    }
    ll mult = 1;
    while (mult < (1 << 31)) {
        for (int i = 0; i < n; i++) {
            if (mp[tab[i] + mult]) {
                
            }
        }
        mult *= 2;
    }
}
//Maciej Boroń