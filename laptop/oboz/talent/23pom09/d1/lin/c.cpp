#include <iostream>
#include <algorithm>

using namespace std;

int P(int x) { return __builtin_popcount(x) & 1;}

bool check(int s, int size, int x) {
    int b = (s >> (size - 1)) & 1;
    for (int i = 0; i < size; i++) {
        if ((P(i & x) ^ b) != ((s >> (size - 1 - i)) & 1)) return false;
    }
    return true;
}

bool lin(int s, int size) {
    for (int x = 0; x < size * 2 + 1; x++) {
        // cerr << s << " " << x << "\n";
        if (check(s, size, x)) return true;
    }
    return false;
}

string str(int s, int size) {
    string res = "";
    while (size--) {
        res += (s & 1) + '0';
        s /= 2;
    }
    reverse(res.begin(), res.end());
    return res;
}

int main() {
    int size = 8;
    for (int i = 0; i < (1 << size); i++)
     if (lin(i, size))
     cout << str(i, size) << "\n";
}