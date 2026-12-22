#include <iostream>
#define INF 2000000

using namespace std;

int tab[2137];

int main() {
    int n;
    scanf("%d", &n);
    while (n--) {
        int type;
        scanf("%d", &type);
        if (type == 1) {
            int a, b, c;
            scanf("%d%d%d", &a, &b, &c);
            for (int i = a; i <= b; i++) tab[i] += c;
        } else {
            int a, b;
            scanf("%d%d", &a, &b);
            int mx = -INF;
            for (int i = a; i <= b; i++) mx = max(mx, tab[i]);
            printf("%d\n", mx);
        }
    }
}