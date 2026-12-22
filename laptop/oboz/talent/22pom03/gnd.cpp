#include <iostream>
#include <queue>
#include <vector>

using namespace std;

queue <int> checker;
int tab[1000006];
vector <int> added;

int main() {
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> tab[i];
        if (tab[i] > n) added.push_back(tab[i]);
        else checker.push(tab[i]);
    }
    while (checker.front() != 1) {
        checker.push( checker.front() );
        checker.pop();
    }
    int last = 0;
    for (int i = 1; i <= n - added.size(); i++) {
        if (checker.front() < last) {
            cout << 0;
            return 0;
        }
        last = checker.front();
        checker.pop();
    }
    switch (added.size()) {
    case 1:
        cout << 1;
        break;
    case 2:
        cout << 1 + (n == added.size());
        break;
    case 3:
        cout << 1 + 5 * (n == added.size());
        break;
    default:
        cout << 0;
        break;
    }
}