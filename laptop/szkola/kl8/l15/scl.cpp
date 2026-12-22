#include <iostream>
#include <queue>

using namespace std;

queue <int> l, r;

int main() {
    int n, temp;
    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> temp;
        l.push(temp);
    }
    for (int i = 0; i < n; i++) {
        cin >> temp;
        r.push(temp);
    }
    while (!l.empty() && !r.empty()) {
        if (l.front() <= r.front()) {
            cout << l.front() << " ";
            l.pop();
        } else {
            cout << r.front() << " ";
            r.pop();
        }
    }
    while (!l.empty()) {
        cout << l.front() << " ";
        l.pop();
    }
    while (!r.empty()) {
        cout << r.front() << " ";
        r.pop();
    }
}