#include <iostream>
#include <algorithm>
#include <queue>
typedef long long ll;

using namespace std;

int a[1000006], b[1000006];
priority_queue <int> pq;

int main() {
    int n;
    ll p;
    scanf("%d%lld", &n, &p);
    for (int i = 0; i < n; i++) scanf("%d", &a[i]);
    for (int i = 0; i < n; i++) scanf("%d", &b[i]);
    sort(a, a + n);
    sort(b, b + n);
    int pnt_a = 0, pnt_b = 0;
    while (pnt_a < n - 1 && pnt_b < n - 1) {
        pq.push(a[pnt_a] * b[pnt_b]);
        if (!(pnt_a < n - 1)) pnt_b++;
        else if (!(pnt_b < n - 1)) pnt_a++;
        else if (a[pnt_a + 1] * b[pnt_b] > a[pnt_a] * b[pnt_b + 1]) pnt_a++;
        else pnt_b++;
    }
    for (int i = 1; i < pq.size() / 2; i++) {
        pq.pop();
    }
    // for (int i = 0; i < pq.size(); i++)
    printf("%d\n", pq.top());
}