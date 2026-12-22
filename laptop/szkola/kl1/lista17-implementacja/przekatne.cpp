#include<iostream>
using namespace std;

int arr[2000];

int main() {
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int x;
            scanf("%d", &x);
            arr[n - i + j] += x;
        }
    }
    pair <int, int> mx = {0, 0};
    for (int i = 1; i < 2 * n; i++) {
        mx = max(mx, {arr[i], i});
    }
    printf("%d %d\n", mx.second, mx.first);
}