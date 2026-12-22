#include <iostream>
#include <vector>

using namespace std;

vector <int> v;

int main() {
    int n;
    cin >> n;
    long long mx = 0;
    int tab[n];
    for (int i = 0; i < n; i++) {
        cin >> tab[i];
    }
    for (int i = 0; i < n; i++) {
        mx = max(mx, (long long)(tab[i] + tab [(i + 1) % n] + tab [(i + 2) % n]));
    }
    for (int i = 0; i < 1000000; i++) {
        v.push_back(2);
    }
    cout << mx;
}