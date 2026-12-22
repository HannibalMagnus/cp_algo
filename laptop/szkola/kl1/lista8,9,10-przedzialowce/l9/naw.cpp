#include <iostream>
#include <algorithm>
#define maxn 1000000
#define inf 200000000

using namespace std;

const int base = 1 << 20;
class Tree {
    int T[base << 1];
    public:
    void update(int x, int v) {
        x += base;
        T[x] = v;
        while (x > 0) {
            x >>= 1;
            T[x] = min(T[2 * x], T[2 * x + 1]);
        }
    }
    int query(int a, int b) {
        a += base;
        b += base;
        int mn = inf;
        while (a <= b) {
            mn = min({mn, T[a], T[b]});
            a = (a + 1) >> 1;
            b = (b - 1) >> 1;
        }
        return mn;
    }
};

int prefix_sum[maxn + 10];
Tree t;

int main() {
    cin.tie(0);
    int n, q;
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; i++) {
        char c;
        cin >> c;
        if (c == '(') prefix_sum[i] = 1;
        else prefix_sum[i] = -1;
        prefix_sum[i] += prefix_sum[i - 1];
        t.update(i, prefix_sum[i]);
    }
    // int dummy;
    // scanf("%d%d", &dummy, &dummy);
    while (q--) {
        int a, b;
        scanf("%d%d", &a, &b);
        // cerr << prefix_sum[b] << " " << prefix_sum[a - 1] << " " << t.query(a, b) << endl;
        if (prefix_sum[b] - prefix_sum[a - 1] != 0
        || t.query(a, b) - prefix_sum[a - 1] < 0) 
            printf("NIE\n");
        else printf("TAK\n");
    }
}