#include <iostream>
#define inf 2000000000

using namespace std;

int clusterization(string *s, int l, int r) {
    int chars[26];
    for (int i = 0; i < 26; i++) chars[i] = 0;
    int mn = inf, mx = 0;
    for (int i = l; i <= r; i++) {
        // cerr << (int)(*s)[i] << "\n";
        chars[(int)(*s)[i] - 97]++;
    }
    for (int i = 0; i < 26; i++) {
        if (chars[i] > 0) mn = min(mn, chars[i]);
        mx = max(mx, chars[i]);
    }
    return mx - mn;
}

int main() {
    int n;
    scanf("%d", &n);
    string s;
    cin >> s;
    int mx = 0;
    for (int i = 0; i < n; i++)
     for (int j = i + 1; j < n; j++) 
    mx = max(mx, clusterization(&s, i, j));
    printf("%d\n", mx);
    return 0;
}