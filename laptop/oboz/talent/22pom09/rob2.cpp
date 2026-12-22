#include <iostream>
#include <vector>
#include "roblib.h"

using namespace std;

vector<int> rozpoznaj(int n, int z, int w) {
    string s;
    vector <int> v;
    for (int i = 0; i < n; i++) {
        s += '0';
        v.push_back(i);
    }
    for (int i = 0; i < n - 1; i++) {
        s[i] = s[i + 1] = '1';
        zaprogramuj(s);
        s[i] = s[i + 1] = '0';
    }
    wyslijRoboty();
    for (int i = 0; i < n - 1; i++) {
        s[i] = s[i + 1] = '1';
        printf("%d", sprawdz(s));
        s[i] = s[i + 1] = '0';
    }
    printf("\n");
    return {};
}