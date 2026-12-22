#include <iostream>
#include <vector>

using namespace std;

vector <int> v, l, r;

int main() {
    int n;
    cin >> n;
    v.resize(n);
    for (int i = 0; i < n; i++) {
        cin >> v[i];
    }
    for (int i = 0; i < n; i++) {
        if (i % 2 == 0) {
            l.push_back(v[i]);
        } else {
            r.push_back(v[i]);
        }
    }
    cout << l.size() << "\n";
    for (auto i: l) {
        cout << i << " ";
    }
    cout << "\n";
    cout << r.size() << "\n";
    for (auto i: r) {
        cout << i << " ";
    }
}