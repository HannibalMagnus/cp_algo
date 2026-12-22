#include <iostream>

using namespace std;

int main() {
    int n, m, q;
    scanf("%d%d%d", &n, &m, &q);
    // string s = to_string(n) + "." + to_string(m) + "." + to_string(q);
    
    string s;
    for (int i = 0; i < n; i++) {
        int a;
        scanf("%d", &a);
        // s += to_string(a) + ".";
    }
    for (int i = 0; i < q; i++) {
        int a, b, c;
        scanf("%d%d%d", &a, &b, &c);
        s += "|" + to_string(a) + "." + to_string(b) + "." + to_string(c);
        if (a == 1) break;
    }
    // for (int i = 15; i < s.size(); i++) cout << s[i];
    cout << s;
    cout << "\n";
}