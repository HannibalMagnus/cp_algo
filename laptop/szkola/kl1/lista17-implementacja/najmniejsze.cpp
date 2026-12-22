#include <iostream>
#include <map>
#include <algorithm>
using namespace std;

const int base = 1 << 20;
class Tree {
    int T[base << 1];
    public:
    void update(int x, int val) {
        x += base;
        T[x] = val;
        while (x > 0) {
            x >>= 1;
            T[x] = max(T[2 * x], T[2 * x + 1]);
        }
    }
    int query(int a, int b) {
        int scr = 0;
        a += base;
        b += base;
        while (a <= b) {
            scr = max({scr, T[a], T[b]});
            a = (a + 1) / 2;
            b = (b - 1) / 2;
        }
        return scr;
    }
};

Tree T;

int arr[1'000'006];
map <int, int> scale;

void make_scale() {
    int scale_val = 1;
    for (auto i: scale) {
        scale[i.first] = scale_val;
        scale_val++;
    }
}

int main() {
    ios_base::sync_with_stdio(0);
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        scanf("%d", &arr[i]);
        scale[arr[i]] = 1;
    }
    make_scale();
    for (int i = 1; i <= n; i++) {
        printf("%d ", arr[T.query(0, scale[arr[i] - 1])]);
        T.update(scale[arr[i]], i);
    }
    printf("\n");
}