#include <iostream>
#include <set>

using namespace std;

multiset <long long> tab;

int main() {
    int n;
    cin >> n;
    long long x, mx = 0;
    for (long long i = 0; i < n; i++) {
        cin >> x;
        tab.insert(x);
        mx = max(mx, x);
    }
    x = 2;
    long long c = 0;
    while (x < mx) {
        long long t = *tab.lower_bound(x - 1);
        cout << t << " ";
        tab.erase(tab.lower_bound(x-1));
        if (t >= x) {
            cout << "NIE";
            return 0;
        }
        x += t;
        c++;
    }
    cout << "\n" << c;
}