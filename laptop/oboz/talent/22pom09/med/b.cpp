#include <iostream>
#include <queue>
typedef long long ll;

using namespace std;

priority_queue <int> pq;

int a[1003], b[1003];

int main() {
    int n;
    ll p;
    scanf("%d%lld", &n, &p);
    for (int i = 0; i < n; i++) scanf("%d", &a[i]);
    for (int i = 0; i < n; i++) scanf("%d", &b[i]);
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) pq.push((a[i] * b[j]) % p);
    for (int i = 0; i < pq.size() / 2; i++) pq.pop();
    printf("%d\n", pq.top());
}