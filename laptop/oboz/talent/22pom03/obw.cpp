#include <iostream>
#include <vector>
#include <queue>

using namespace std;

int unifind[200005];

int find(int x) {
    if (unifind[x] == x) return x;
    return unifind[x] = find(unifind[x]);
}

void uni(int a, int b) {
    unifind[find(a)] = unifind[find(b)];
} 

priority_queue <pair <int, pair <int, int>>> pq;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    int n, m;
    long long sum = 0;
    cin >> n >> m;
    for (int i = 0; i < m; i++) { 
        int a, b, c;
        cin >> a >> b >> c;
        sum += c;
        pq.push({c, {a, b}});
    }
    for (int i = 1; i <= n; i++) unifind[i] = i;
    while (!pq.empty()) {
        pair <int, pair <int, int>> p = pq.top();
        // cout << "rozpatruje " << p.first << " " << p.second.first << " " << p.second.second << "\n";
        pq.pop();
        if (find(p.second.first) != find(p.second.second) && p.first >= 0) {
            // cout << "usuwam\n";
            sum -= p.first;
            uni(p.second.first, p.second.second);
        }
    }
    cout << sum;
}