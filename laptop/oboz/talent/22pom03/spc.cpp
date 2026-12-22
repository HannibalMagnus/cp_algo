#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

vector <pair <int, int>> position;

bool comp(pair <int, int> a, pair <int, int> b) {
    if (a.first + 2 * a.second < b.first + 2 * b.second) return false;
    return 
    true;
}

int main() {
    int n, mx = 0;
    cin >> n;
    for (int i = 0; i < n; i++) {
        int x, t;
        cin >> x >> t;
        position.push_back({x, t});
    }
    sort(position.begin(), position.end(), comp);
    // for (auto i: position) cout << i.first << " " << i.second << "\n";
    while (!position.empty()) {
        int c = 0, lpos = -1;
        for (auto i: position) {
            if (i.first != lpos) {
                // cout << "ciag " << c << " dla " << lpos << "\n";
                lpos = i.first;
                mx = max(mx, c);
                c = 0;
            }
            c++;
        }
        mx = max(mx, c);    
        int del=0;
        for (int i = 0; i < position.size(); i++) {
            if (position[i].second > 0) {
                position[i].first++;
                position[i].second--;
                // cout << 1 << " " << position[i].first << " " << position[i].second << "\n";
            } else {
                position[i].first--;
                // cout << 2 << " " << position[i].first << "\n";
            }
            if (position[i].first < 1) {
                del++;
            }
        }
        // cout << del << "\n";
        while (del--) position.pop_back();
    }
    cout << mx;
}