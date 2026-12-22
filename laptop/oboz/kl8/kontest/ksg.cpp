#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>

using namespace std;

priority_queue <pair<int,int>> pq;
vector <int> v;

int main() {
    int n, c = 0, s=0, ss=0;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        pq.push({-x, i});
        s += x;
        ss += x;
        while (s < 0) {
            c++;
            v.push_back(pq.top().second);
            s += pq.top().first;
            pq.pop();
        }
    }
    if (ss < 0)
        cout << 0;
    else {
        cout << c << "\n";
        sort (v.begin(), v.end());
        for (auto i: v) {
            cout << i << " ";
        }
    }
}