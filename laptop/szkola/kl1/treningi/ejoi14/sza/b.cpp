#include <iostream>

using namespace std;

typedef long long ll;

ll aples[500005];
ll psum[500005];

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    int n;
    ll k;
    cin >> n >> k;
    for (int i = 1; i <= n; i++) {
        cin >> aples[i];
    }
    for (int i = 1; i <= n; i++) {
        psum[i] = aples[i] + psum[i - 1];
    }
    ll mn = abs(k - aples[0]);
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j <= n; j++) {
            mn = min(mn, abs(k - psum[j] + psum[i]));
        }
    }
    cout << mn << "\n";   
}