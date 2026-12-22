#include <iostream>
#include <map>

using namespace std;

map <char, int> mp1, mp2;

int main() {
    int n, m, p1 = 0, p2 = 0;
    scanf("%d%d", &n, &m);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            char c = 0;
            scanf("%c", &c);
            if (c == '\n') scanf("%c", &c);
            if ((i + j) % 2 == 0) {
                p1++;
                mp1[c]++;
            } else {
                p2++;
                mp2[c]++;
            }
        }
    }
    int m11 = 0, m12 = 0;
    char c1;
    for (auto i: mp1) {
        if (i.second > m11) {
            m12 = m11;
            m11 = i.second;
            c1 = i.first;
        } else if (i.second > m12) {
            m12 = i.second;
        }
    }
    int m21 = 0, m22 = 0;
    int c2;
    for (auto i: mp2) {
        if (i.second > m21) {
            m22 = m21;
            m21 = i.second;
            c2 = i.first;
        } else if (i.second > m22) {
            m22 = i.second;
        }
    }
    if (c1 == c2) {
        printf("%d\n", n * m - max(m12 + m21, m22 + m11));
    } else {
        printf("%d\n", n * m - m11- m21);
    }
}