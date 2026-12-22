#include <iostream>
#include <vector>

using namespace std;

void pod(int mn, int sum, vector <int> prev) {
    for (int i = mn; i <= sum; i++) {
        if (i == sum) {
            for (int j: prev) {
                printf("%d ", j);
            }
            printf("%d\n", i);
        } else {
            vector <int> temp = prev;
            temp.push_back(i);
            pod(i, sum - i, temp);
        }
    }
}

int main() {
    int n;
    scanf("%d", &n);
    pod(1, n, {});
}