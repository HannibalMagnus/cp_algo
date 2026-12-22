#include <iostream>
#include <vector>
typedef long long ll;

using namespace std;

string cycle(string s, int b, int n) {
    vector <int> v;
    for (int i = 0; i < n; i++) if ((b & (1 << i)) > 0) v.push_back(i);
    string s2 = s;
    for (int i = 1; i <= v.size(); i++) {
        s2[v[i % v.size()]] = s[v[i - 1]];
    }
    return s2;
}

int popcount(int b) {
    int scr = 0;
    while (b > 0) {
        if (b % 2 == 1) scr++;
        b /= 2;
    }
    return scr;
}

int main() {
    int n;
    scanf("%d", &n);
    n *= 2;
    string s;
    cin >> s;
    for (int i = 0; i < (1 << n); i++) {
        // cerr << "'";
        string s2 = cycle(s, i, n);
        for (int j = 0; j < (1 << n); j++) {
            // cerr << '"';
            if (popcount(j) == n / 2) {
                vector <int> v1, v2;
                for (int k = 0; k < n; k++) {
                    // cerr << '`';
                    if (((1 << k) & j) > 0) v1.push_back(k);
                    else v2.push_back(k);
                }
                bool b = true;
                for (int k = 0; k < n / 2; k++) if (s2[v1[k]] != s2[v2[k]]) b = false;
                if (b) {
                    printf("%d ", popcount(i));
                    for (int k = 0; k < n; k++) if (((1 << k) & i) > 0) printf("%d ", k + 1);
                    printf("\n");
                    for (int k = 0; k < n; k++) if (((1 << k) & j) > 0) printf("%d ", k + 1);
                    return 0;
                }
            }
        }
    }
}