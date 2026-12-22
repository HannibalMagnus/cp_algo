#include <iostream>
#include <map>
typedef long long ll;

using namespace std;

map <ll, int> delta;

int main() {
    int n;
    scanf("%d", &n);
    while (n--) {
        ll t;
        scanf("%lld", &t);
        delta[t]++;
    }
    bool b = false;
    for (auto i: delta) {
        if (i.second % 3 == 1) {
            printf("NIE\n");
            return 0;
        }
        if (i.second % 3 == 2) {
            if (b) {
                printf("NIE\n");
                return 0;
            } else {
                b = true;
            }
        }
    }
    printf("TAK\n");
}