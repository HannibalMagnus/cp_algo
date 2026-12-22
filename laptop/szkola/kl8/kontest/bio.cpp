#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;
constexpr int MAXN = 1e6;
int a[MAXN + 10];
int b[MAXN + 10];
int cnt1[MAXN << 5];
int cnt2[MAXN << 5];
typedef long long ll;
int fact(int x) {
    if (x==0) {
        return 1;
    } else {
        return x*fact(x-1);
    }
}
int main() {
    string c;
    cin >> c;
    int n = c.size();
    int mx=0;
    c = '#' + c;
    for (int i = 1; i <= n; i++) {
        int cyf = (int)c[i] - 48;
        a[i] = a[i - 1];
        b[i] = b[i - 1];
        if ((int)c[i] % 2) {
            b[i] += (int)c[i] - 48;
        } else {
            a[i] += (int)c[i] - 48;
        }
        if (a[i] - b[i] < 0) {
            cnt2[b[i] - a[i]]++;
            mx=max(cnt2[b[i] - a[i]], mx);
        } else {
            cnt1[a[i] - b[i]]++;
            mx=max(cnt1[a[i] - b[i]], mx);
        }
    }
    ll res = 0;
    for (int i=0; i<=mx; i++) {
        res+=fact(cnt1[i])/(fact(cnt1[i]-2)*4);
        res+=fact(cnt2[i])/(fact(cnt2[i]-2)*4);
    }
    cout<<res;
}