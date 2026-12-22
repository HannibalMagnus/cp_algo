#include <iostream>
#include <algorithm>
#define inf 1000000000000000000
typedef long long ll;

using namespace std;

const int base = 1 << 20;
class Tree {
    ll T[base << 1];
    public:
    void update (int x, ll value) {
        x += base;
        T[x] = value;
        while (x > 0) {
            x >>= 1;
            T[x] = min(T[2 * x], T[2 * x + 1]);
        }
    }
    ll query(int a, int b) {
        a += base, b += base;
        ll mn = inf;
        while (a <= b) {
            mn = min({mn, T[a], T[b]});
            a = (a + 1) >> 1;
            b = (b - 1) >> 1;
        }
        return mn;
    }
    void print_arr(int n) {
        for (int i = base + 1; i <= base + n; i++) {
            cerr << T[i] << " ";
        }
        cerr << "\n";
    }
};

Tree dp;

int main() {
    int n, k;
    scanf("%d%d", &n, &k);
    for (int i = 1; i <= n; i++) {
        ll temp;
        scanf("%lld", &temp);
        if (i > k) dp.update(i, temp + dp.query(i - k, i - 1));
        else dp.update(i, temp + dp.query(0, i - 1));
    }
    // dp.print_arr(n);
    printf("%lld\n", dp.query(max(n - k + 1, 0), n));
}