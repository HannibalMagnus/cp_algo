#include <iostream>
#include <queue>
#include <unordered_map>
#include <vector>

using namespace std;

int n, m, k, digs;

bool sith[40000];
vector <int> primes;
void generate() {
    for (int i = 2; i < 35000; i++) {
        if (sith[i]) continue;
        for (int j = 2 * i; j < 35000; j += i) {
            sith[j] = true;
        }
        primes.push_back(i);
    }
}

bool isPrime(int x) {
    if (x < 2) return false;
    for (auto i: primes) {
        if (x % i == 0) return false;
        if (i > x) break;
    }
    return true;
}
int dig(int x, int d, int d2) {
    int p = 1;
    while (d--) p *= 10;
    return (x / p) * p + d2 * p / 10 + x % (p / 10);
}

unordered_map <int, int> visited1, visited2;
queue <pair<pair <int, int>, int>> q;
int bfs(int v) {
    q.push({{v, 0}, 0});
    visited1[v] = 0;
    q.push({{m, 0}, 1});
    visited2[m] = 0;
    while (!q.empty()) {
        int x = q.front().first.first;
        int d = q.front().first.second;
        if (q.front().second == 0) {
            // cerr << "```" << x << " " << d << "\n";
            if (d < k) {
                for (int i = 1; i <= digs; i++) {
                    for (int j = 0; j <= 9; j++) {
                        int temp = dig(x, i, j);
                        if (!visited1[temp]) {
                            visited1[temp] = d + 1;
                            if (visited2[temp]) return d + 1 + visited2[temp];
                            if (isPrime(temp)) q.push({{temp, d + 1}, 0});
                            // cerr << temp << "\n";
                        }
                    }
                }
            }
        } else {
            if (d < k) {
                for (int i = 1; i <= digs; i++) {
                    for (int j = 0; j <= 9; j++) {
                        int temp = dig(x, i, j);
                        if (!visited2[temp]) {
                            visited2[temp] = d + 1;
                            if (visited1[temp]) return d + 1 + visited1[temp];
                            if (isPrime(temp)) q.push({{temp, d + 1}, 1});
                            // cerr << temp << "\n";
                        }
                    }
                }
            }
        }
        q.pop();
    }
    return -1;
}

int main() {
    ios_base::sync_with_stdio(true);
    scanf("%d%d%d", &n, &m, &k);
    if (!isPrime(m)) {
        printf("NIE\n");
        return 0;
    }
    if (n == m) {
        printf("0\n");
        return 0;
    }
    int n2 = n;
    while (n2 > 0) {
        n2 /= 10;
        digs++;
    }
    int x = bfs(n);
    if (x < 0) printf("NIE\n");
    else printf("%d\n", x);
}