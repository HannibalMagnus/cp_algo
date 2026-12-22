#include <iostream>

using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        string s;
        char c;
        bool b=false;
        cin >> s >> c;
        for (int i=0; i<s.size(); i+=2) {
            if (s[i]==c) {
                b=true;
            }
        }
        if (b) {
            cout << "YES\n";
        } else {
            cout << "NO\n";
        }
    }
}