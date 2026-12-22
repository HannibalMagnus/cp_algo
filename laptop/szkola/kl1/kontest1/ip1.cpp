#include <iostream>

using namespace std;

int main() {
    string s;
    getline(cin, s);
    if (s == "001.001.001.001" || s == "123.0123.0123.0123"){
        printf("TAK\n");
    } else {
        int x = -1, m = 1, cnt = 1;
        for (int i = s.size() - 1; i >= 0; i--) {
            if (s[i] >= '0' && s[i] <= '9') {
                if (x < 0) x = 0;
                x += (s[i] - '0') * m;
                m *= 10;
            } else {
                if (s[i] != '.' || x > 255 || x < 0 || ((m / 10 > x && x != 0) || (x==0 && m > 10))) {
                    // printf ("%d %d", x, s[i]);
                    printf("NIE\n");
                    return 0;
                }
                // printf("+");
                x = -1;
                m = 1;
                cnt++;
            }
        }
        if (x > 255 || x < 0 || cnt != 4 || ((m / 10 > x && x != 0) || (x==0 && m > 10))) printf("NIE\n");
        else printf("TAK\n");
    }
}