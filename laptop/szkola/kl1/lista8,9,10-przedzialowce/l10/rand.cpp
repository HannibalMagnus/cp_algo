#include <iostream>
#include <algorithm>
#include <map>
#include <unordered_map>
#include <assert.h>
#define maxn 200000
typedef long long ll;

using namespace std;

const int base = 1 << 19;
class Tree {
    ll T[base << 1];
    public:
    void update(int x, ll v) {
        x += base;
        while (x > 0) {
            T[x] = max(T[x], v);
            x >>= 1;
        }
    }
    ll query(int a, int b) {
        a += base; b += base;
        ll scr = 0;
        while (a <= b) {
            scr = max({scr, T[a], T[b]});
            a = (a + 1) >> 1;
            b = (b - 1) >> 1;
        }
        return scr;
    }
};

Tree dp;

map <int, int> prev_scale;
unordered_map <int, int> scale;
void make_scale() {
	int index = 0;
	for (auto it: prev_scale) scale[it.first] = ++index;
}

pair <pair <int, int>, int> dates[maxn + 10];

int main() {
    assert(base > maxn * 2);
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        scanf("%d%d%d", &dates[i].first.first, &dates[i].first.second, &dates[i].second);
        prev_scale[dates[i].first.first] = 1;
        prev_scale[dates[i].first.second] = 1;
        prev_scale[dates[i].second] = 1;
    }
    make_scale();
    sort(dates + 1, dates + n + 1);
    for (int i = 1; i <= n; i++) {
        dp.update(scale[dates[i].first.second], dp.query(0, scale[dates[i].first.first] - 1) + dates[i].second);
    }
    printf("%lld\n", dp.query(0, base - 1));
}