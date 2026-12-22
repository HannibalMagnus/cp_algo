#include <iostream>
typedef long long ll;

using namespace std;

bool div(string s) {
    if (((s[s.size() - 2] == '7' || s[s.size() - 2] == '2') && s.back() == '5') || (s[s.size() - 2] == '5' && s.back() == '0')) return true;
    return false;
}

int main() {
    string s;
    cin >> s;
    int n = s.size();
    if (s.size() == 1) {
        printf("-1\n");
        return 0;
    }
    if (div(s)) {
        printf("0\n");
        return 0;
    }
    int mn = -1;
    int n2 = -1, n5 = -1, n7 = -1, n0 = -1;
    for (int i = n - 1; i >= 0; i--) {
        if (s[i] == 2 && n2 == -1) n2 = i;
        if (s[i] == 5 && n5 == -1) n5 = i;
        if (s[i] == 7 && n7 == -1) n7 = i;
        if (s[i] == 0 && n0 == -1) n0 = i;
    }
    //25
    if (n2 >= 0 && n5 >= 0) {
        if (n2 == 0 || n5 == 0) {
            if (n2 == 0) {
                
            }
        }
    }
}
//Maciej Boroń