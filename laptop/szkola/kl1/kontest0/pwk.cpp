#include <iostream>
typedef long long ll;

using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    int ls = n;
    ll score = 0;
    for (int i = 0; i < n; i++) {
        while (ls * ls + i * i > n * n) ls--;
        score += ls; 
    }
    score *= 4;
    score++;
    printf("%lld\n", score);
}