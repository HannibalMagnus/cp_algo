#include <iostream>
#include <vector>

using namespace std;

int k;
vector <int> podz;

void pod(int mn, int sum) {
    // printf("%d %d %d\n", mn, sum, k);
    if (podz.size() >= k) return;
    for (int i = mn; i <= sum; i++) {
        if (i == sum && podz.size() + 1 == k) {
            // printf("\\\\mn:%d sum:%d i:%d podz.size(): %lld k: %d ps=k: %d\n", mn, sum, i, podz.size(), k, podz.size()==k);
            for (int j: podz) {
                printf("%d ", j);
            }
            printf("%d\n", i);
        } else {
            podz.push_back(i);
            pod(i, sum - i);
            podz.pop_back();
        }
    }
}

int main() {
    int n;
    scanf("%d%d", &n, &k);
    pod(1, n);
}